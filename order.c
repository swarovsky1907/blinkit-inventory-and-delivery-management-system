#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "order.h"
#include "customer.h"
#include "rider.h"
#include "store.h"
extern void saveAllData();
int nextOrderID = 1;

// ---------------- ITEM CATALOG ----------------
typedef struct ItemCatalog {
    int id;
    char name[50];
    struct ItemCatalog* next;
} ItemCatalog;

ItemCatalog* itemHead = NULL;

// add item
void addItemCatalog(int id, char name[]){
    ItemCatalog* n = malloc(sizeof(ItemCatalog));
    n->id = id;
    strcpy(n->name, name);
    n->next = itemHead;
    itemHead = n;
}

// get ID from name
int getItemID(char name[]){
    ItemCatalog* t = itemHead;
    while(t){
        if(strcmp(t->name, name) == 0)
            return t->id;
        t = t->next;
    }
    return -1;
}

// get name from ID
char* getItemName(int id){
    ItemCatalog* t = itemHead;
    while(t){
        if(t->id == id)
            return t->name;
        t = t->next;
    }
    return "Unknown";
}

// display items
void displayItems(){
    ItemCatalog* t = itemHead;
    printf("\nAvailable Items:\n");
    while(t){
        printf("%d -> %s\n", t->id, t->name);
        t = t->next;
    }
}

// ---------------- CREATE ORDER ----------------
Order* createOrder(int item,int qty){
    Order* o = malloc(sizeof(Order));
    o->orderID = nextOrderID++;
    o->itemID = item;
    o->quantity = qty;
    o->amount = 0;
    o->status = 0;
    o->timestamp = time(NULL);
    o->next = NULL;
    return o;
}

// ---------------- ADD ORDER ----------------
Order* addOrder(Order* head,Order* n){
    n->next = head;
    return n;
}

// ---------------- REMOVE ORDER ----------------
Order* removeOrder(int id,Order** head){
    Order *c=*head,*p=NULL;

    while(c){
        if(c->orderID==id){
            if(!p) *head=c->next;
            else p->next=c->next;
            return c;
        }
        p=c; c=c->next;
    }
    return NULL;
}

// ---------------- PLACE ORDER ----------------
void placeOrder(){
    int accID, qty;
    char itemName[50];

    printf("Enter Account ID: ");
    scanf("%d",&accID);

    CustomerNode* cn=searchCustomer(customerRoot,accID);
    if(!cn){ printf("Customer not found\n"); return; }

    displayItems();

    printf("Enter Item Name: ");
    scanf(" %[^\n]", itemName);

    int itemID = getItemID(itemName);
    if(itemID == -1){
        printf("Item not found!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d",&qty);

    Store* s=findBestStore(cn->data.pincode,itemID,qty);
    if(!s){ printf("Item unavailable\n"); return; }

    Rider* r=findAvailableRider(riderRoot,s->id);
    if(!r) r=findNearestRider(riderRoot,s->id);

    if(!r){ printf("No rider available\n"); return; }

    Order* o=createOrder(itemID,qty);

    o->amount = findPrice(s,itemID,qty);
    if(o->amount==0){
        printf("Price error\n");
        free(o);
        return;
    }

    o->storeID=s->id;
    o->riderID=r->id;

    s->orders=addOrder(s->orders,o);
    cn->data.pendingOrders=addOrder(cn->data.pendingOrders,o);

    r->available=0;
    reduceInventory(s,itemID,qty);
    saveAllData();
    printf("Order placed successfully!\n");
}

// ---------------- DELIVER ORDER ----------------
void deliverOrder(){
    int id,oid;

    printf("Enter Account ID: ");
    scanf("%d",&id);

    CustomerNode* cn=searchCustomer(customerRoot,id);
    if(!cn){ printf("Customer not found\n"); return; }

    printf("Enter Order ID: ");
    scanf("%d",&oid);

    Order* temp=cn->data.pendingOrders;
    while(temp && temp->orderID!=oid) temp=temp->next;

    if(!temp){ printf("Order not found\n"); return; }

    if(cn->data.balance < temp->amount){
        printf("Insufficient balance\n"); return;
    }

    Order* o=removeOrder(oid,&cn->data.pendingOrders);

    cn->data.balance -= o->amount;
    cn->data.totalSpent += o->amount;

    o->status=1;
    o->next=cn->data.completedOrders;
    cn->data.completedOrders=o;

    RiderNode* rn=searchRider(riderRoot,o->riderID);
    if(rn){
        rn->data.available=1;
        rn->data.income[11]+=o->amount*0.1;
        rn->data.completedLastMonth++;
    }

    StoreNode* sn = searchStore(storeRoot,o->storeID);
    if(sn){
        Order* t = sn->data.orders;
        while(t){
            if(t->orderID == oid){
                t->status = 1;
                break;
            }
            t = t->next;
        }
    }
    saveAllData();
    printf("Order delivered successfully\n");
}
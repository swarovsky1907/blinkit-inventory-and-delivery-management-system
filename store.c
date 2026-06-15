#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "store.h"
#include "distance.h"

StoreNode* storeRoot = NULL;

// ---------------- AVL UTIL ----------------
static int height(StoreNode* n) {
    return n ? n->height : 0;
}

static int max(int a, int b) {
    return (a > b) ? a : b;
}

static StoreNode* newStoreNode(Store s) {
    StoreNode* node = malloc(sizeof(StoreNode));
    node->data = s;
    node->height = 1;
    node->left = node->right = NULL;
    return node;
}

// ---------------- ROTATIONS ----------------
static StoreNode* rightRotate(StoreNode* y) {
    StoreNode* x = y->left;
    y->left = x->right;
    x->right = y;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

static StoreNode* leftRotate(StoreNode* x) {
    StoreNode* y = x->right;
    x->right = y->left;
    y->left = x;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

static int getBalance(StoreNode* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

// ---------------- INSERT STORE ----------------
StoreNode* insertStore(StoreNode* root, Store s) {
    if (!root) return newStoreNode(s);

    if (s.id < root->data.id)
        root->left = insertStore(root->left, s);
    else if (s.id > root->data.id)
        root->right = insertStore(root->right, s);
    else
        return root;

    root->height = 1 + max(height(root->left), height(root->right));

    int balance = getBalance(root);

    // AVL cases
    if (balance > 1 && s.id < root->left->data.id)
        return rightRotate(root);

    if (balance < -1 && s.id > root->right->data.id)
        return leftRotate(root);

    if (balance > 1 && s.id > root->left->data.id) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && s.id < root->right->data.id) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// ---------------- SEARCH ----------------
StoreNode* searchStore(StoreNode* root, int id) {
    if (!root || root->data.id == id)
        return root;

    if (id < root->data.id)
        return searchStore(root->left, id);

    return searchStore(root->right, id);
}

// ---------------- GET PINCODE ----------------
int getStorePincode(int storeID) {
    StoreNode* node = searchStore(storeRoot, storeID);
    if (node) return node->data.pincode;
    return -1;
}

// ---------------- INVENTORY ----------------
void addItem(int storeID, int itemID, int qty, float price) {
    StoreNode* node = searchStore(storeRoot, storeID);
    if (!node) {
        printf("Store not found!\n");
        return;
    }

    Item* i = malloc(sizeof(Item));
    i->itemID = itemID;
    i->quantity = qty;
    i->price = price;
    i->next = node->data.inventory;
    node->data.inventory = i;
}

int checkInventory(Store* s, int itemID, int qty) {
    Item* i = s->inventory;
    while (i) {
        if (i->itemID == itemID && i->quantity >= qty)
            return 1;
        i = i->next;
    }
    return 0;
}

void reduceInventory(Store* s, int itemID, int qty) {
    Item* i = s->inventory;
    while (i) {
        if (i->itemID == itemID) {
            i->quantity -= qty;
            return;
        }
        i = i->next;
    }
}

float findPrice(Store* s, int itemID, int qty) {
    Item* i = s->inventory;
    while (i) {
        if (i->itemID == itemID)
            return i->price * qty;
        i = i->next;
    }
    return 0;
}

// ---------------- FIND BEST STORE ----------------
void findBestHelper(StoreNode* root, int custPin, int itemID, int qty,
                    Store** best, int* minDist) {
    if (!root) return;

    findBestHelper(root->left, custPin, itemID, qty, best, minDist);

    if (checkInventory(&root->data, itemID, qty)) {
        int d = getDistance(custPin, root->data.pincode);
        if (d != -1 && d < *minDist) {
            *minDist = d;
            *best = &root->data;
        }
    }

    findBestHelper(root->right, custPin, itemID, qty, best, minDist);
}

Store* findBestStore(int customerPin, int itemID, int qty) {
    Store* best = NULL;
    int minDist = INT_MAX;

    findBestHelper(storeRoot, customerPin, itemID, qty, &best, &minDist);

    return best;
}

// ---------------- DISPLAY ----------------
void displayStores(StoreNode* root) {
    if (!root) return;

    displayStores(root->left);

    printf("\nStore ID:%d Pin:%d\n", root->data.id, root->data.pincode);

    Item* i = root->data.inventory;
    while (i) {
        printf("Item %d → Qty:%d Price:%.2f\n",
               i->itemID, i->quantity, i->price);
        i = i->next;
    }

    displayStores(root->right);
}

// ---------------- FILE SAVE ----------------
void saveStores(StoreNode* root, FILE* fp){
    if(!root) return;

    saveStores(root->left, fp);

    fprintf(fp, "%d,%d\n",
        root->data.id,
        root->data.pincode
    );

    saveStores(root->right, fp);
}

// ---------------- FILE LOAD ----------------
StoreNode* loadStores(StoreNode* root, FILE* fp){
    Store s;

    while(fscanf(fp, "%d,%d\n", &s.id, &s.pincode) == 2){
        s.inventory = NULL;
        s.orders = NULL;

        root = insertStore(root, s);
    }

    return root;
}

void saveInventory(StoreNode* root, FILE* fp){
    if(!root) return;

    saveInventory(root->left, fp);

    Item* i = root->data.inventory;
    while(i){
        fprintf(fp, "%d,%d,%d,%.2f\n",
            root->data.id,   // storeID
            i->itemID,
            i->quantity,
            i->price
        );
        i = i->next;
    }

    saveInventory(root->right, fp);
}

void loadInventory(FILE* fp){
    int storeID, itemID, qty;
    float price;

    while(fscanf(fp, "%d,%d,%d,%f\n",
        &storeID, &itemID, &qty, &price) == 4)
    {
        addItem(storeID, itemID, qty, price);
    }
}

static StoreNode* minValueStore(StoreNode* node){
    while(node && node->left)
        node = node->left;
    return node;
}


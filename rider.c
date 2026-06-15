#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "rider.h"
#include "store.h"
#include "distance.h"

RiderNode* riderRoot = NULL;

// ---------- AVL UTILS ----------
static int height(RiderNode* n){ return n ? n->height : 0; }
static int max(int a,int b){ return a>b?a:b; }

RiderNode* newNode(Rider r){
    RiderNode* n = malloc(sizeof(RiderNode));
    n->data = r;
    n->height = 1;
    n->left = n->right = NULL;
    return n;
}

// ---------- ROTATIONS ----------
static RiderNode* rightRotate(RiderNode* y){
    RiderNode* x = y->left;
    y->left = x->right;
    x->right = y;
    y->height = max(height(y->left),height(y->right))+1;
    x->height = max(height(x->left),height(x->right))+1;
    return x;
}

static RiderNode* leftRotate(RiderNode* x){
    RiderNode* y = x->right;
    x->right = y->left;
    y->left = x;
    x->height = max(height(x->left),height(x->right))+1;
    y->height = max(height(y->left),height(y->right))+1;
    return y;
}

static int getBalance(RiderNode* n){
    return n ? height(n->left)-height(n->right) : 0;
}

// ---------- INSERT ----------
RiderNode* insertRider(RiderNode* root, Rider r){
    if(!root) return newNode(r);

    if(r.id < root->data.id)
        root->left = insertRider(root->left,r);
    else if(r.id > root->data.id)
        root->right = insertRider(root->right,r);
    else return root;

    root->height = 1 + max(height(root->left),height(root->right));

    int b = getBalance(root);

    if(b>1 && r.id < root->left->data.id)
        return rightRotate(root);

    if(b<-1 && r.id > root->right->data.id)
        return leftRotate(root);

    if(b>1 && r.id > root->left->data.id){
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(b<-1 && r.id < root->right->data.id){
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// ---------- SEARCH ----------
RiderNode* searchRider(RiderNode* root,int id){
    if(!root || root->data.id==id) return root;
    if(id < root->data.id)
        return searchRider(root->left,id);
    return searchRider(root->right,id);
}

// Display
void displayRiders(RiderNode* root){
    if(!root) return;

    displayRiders(root->left);

    printf("ID:%d Name:%s Pin:%d Available:%d Store:%d\n",
           root->data.id,
           root->data.name,
           root->data.pincode,
           root->data.available,
           root->data.dark_store_id);

    displayRiders(root->right);
}
// ---------- ASSIGN STORE (FIXED) ----------
void assignHelper(StoreNode* root, int pincode, int* minDist, int* assigned){
    if(!root) return;

    assignHelper(root->left, pincode, minDist, assigned);

    int d = getDistance(pincode, root->data.pincode);
    if(d != -1 && d < *minDist){
        *minDist = d;
        *assigned = root->data.id;
    }

    assignHelper(root->right, pincode, minDist, assigned);
}

int assignNearestStore(int pincode){
    int minDist = INT_MAX;
    int assigned = -1;

    assignHelper(storeRoot, pincode, &minDist, &assigned);

    return assigned;
}

// ---------- FIND AVAILABLE ----------
Rider* findAvailableRider(RiderNode* root,int storeID){
    if(!root) return NULL;

    Rider* r = findAvailableRider(root->left,storeID);
    if(r) return r;

    if(root->data.dark_store_id==storeID && root->data.available)
        return &root->data;

    return findAvailableRider(root->right,storeID);
}

// ---------- FIND NEAREST ----------
void nearestHelper(RiderNode* root,int storePin,Rider** best,int* minDist){
    if(!root) return;

    nearestHelper(root->left,storePin,best,minDist);

    if(root->data.available){
        int d = getDistance(storePin, root->data.pincode);
        if(d!=-1 && d < *minDist){
            *minDist = d;
            *best = &root->data;
        }
    }

    nearestHelper(root->right,storePin,best,minDist);
}

Rider* findNearestRider(RiderNode* root,int storeID){
    int pin = getStorePincode(storeID);
    Rider* best=NULL;
    int minDist = INT_MAX;

    nearestHelper(root,pin,&best,&minDist);
    return best;
}

//Delete
static RiderNode* minNodeR(RiderNode* node){
    while(node && node->left)
        node = node->left;
    return node;
}

RiderNode* deleteRiderNode(RiderNode* root, int id){
    if(!root) return root;

    if(id < root->data.id)
        root->left = deleteRiderNode(root->left, id);

    else if(id > root->data.id)
        root->right = deleteRiderNode(root->right, id);

    else{
        if(!root->left || !root->right){
            RiderNode* temp = root->left ? root->left : root->right;

            if(!temp){
                free(root);
                return NULL;
            } else{
                *root = *temp;
                free(temp);
            }
        }
        else{
            RiderNode* temp = minNodeR(root->right);
            root->data = temp->data;
            root->right = deleteRiderNode(root->right, temp->data.id);
        }
    }

    root->height = 1 + max(height(root->left), height(root->right));

    int balance = getBalance(root);

    if(balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    if(balance > 1 && getBalance(root->left) < 0){
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    if(balance < -1 && getBalance(root->right) > 0){
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// SAVE
void saveRiders(RiderNode* root, FILE* fp){
    if(!root) return;

    saveRiders(root->left, fp);

    fprintf(fp, "%d,\"%s\",%d,%d,%d,%d",
        root->data.id,
        root->data.name,
        root->data.pincode,
        root->data.available,
        root->data.dark_store_id,
        root->data.completedLastMonth   // 🔥 NEW FIELD
    );

    // save 12 months income
    for(int i = 0; i < 12; i++){
        fprintf(fp, ",%.2f", root->data.income[i]);
    }

    fprintf(fp, "\n");

    saveRiders(root->right, fp);
}

// LOAD
RiderNode* loadRiders(RiderNode* root, FILE* fp){
    Rider r;

    while(1){
        int read = fscanf(fp, "%d,\"%[^\"]\",%d,%d,%d,%d",
            &r.id,
            r.name,
            &r.pincode,
            &r.available,
            &r.dark_store_id,
            &r.completedLastMonth   // 🔥 NEW FIELD
        );

        if(read != 6) break;

        // read 12 income values
        for(int i = 0; i < 12; i++){
            fscanf(fp, ",%lf", &r.income[i]);
        }

        fscanf(fp, "\n");

        root = insertRider(root, r);
    }

    return root;
}

void collectRiders(RiderNode* root, Rider arr[], int* n){
    if(!root) return;

    collectRiders(root->left, arr, n);

    arr[*n] = root->data;
    (*n)++;

    collectRiders(root->right, arr, n);
}

int partition(Rider arr[], int low, int high, Comparator cmp){
    Rider pivot = arr[high];
    int i = low - 1;

    for(int j = low; j < high; j++){
        if(cmp(arr[j], pivot)){
            i++;
            Rider temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    Rider temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;

    return i+1;
}

void quickSort(Rider arr[], int low, int high, Comparator cmp){
    if(low < high){
        int pi = partition(arr, low, high, cmp);
        quickSort(arr, low, pi - 1, cmp);
        quickSort(arr, pi + 1, high, cmp);
    }
}

int cmpEarnings(Rider a, Rider b){
    double ea = a.income[9] + a.income[10] + a.income[11];
    double eb = b.income[9] + b.income[10] + b.income[11];

    return ea > eb;
}

int cmpOrders(Rider a, Rider b){
    return a.completedLastMonth > b.completedLastMonth;
}

int cmpPincodeEarnings(Rider a, Rider b){
    if(a.pincode != b.pincode)
        return a.pincode < b.pincode;

    double ea = a.income[9] + a.income[10] + a.income[11];
    double eb = b.income[9] + b.income[10] + b.income[11];

    return ea > eb; // descending earnings
}

void displayByEarnings(RiderNode* root){
    Rider arr[100];
    int n = 0;

    collectRiders(root, arr, &n);

    quickSort(arr, 0, n-1, cmpEarnings);

    for(int i=0;i<n;i++){
        printf("ID:%d Name:%s Earnings:%.2f\n",
            arr[i].id,
            arr[i].name,
            arr[i].income[9] + arr[i].income[10] + arr[i].income[11]);
    }
}

void displayByOrders(RiderNode* root){
    Rider arr[100];
    int n = 0;

    collectRiders(root, arr, &n);

    quickSort(arr, 0, n-1, cmpOrders);

    for(int i=0;i<n;i++){
        printf("ID:%d Name:%s Orders:%d\n",
            arr[i].id,
            arr[i].name,
            arr[i].completedLastMonth);
    }
}

void displayByPincodeEarnings(RiderNode* root){
    Rider arr[100];
    int n = 0;

    collectRiders(root, arr, &n);

    quickSort(arr, 0, n-1, cmpPincodeEarnings);

    for(int i=0;i<n;i++){
        printf("Pin:%d ID:%d Name:%s Earnings:%.2f\n",
            arr[i].pincode,
            arr[i].id,
            arr[i].name,
            arr[i].income[9] + arr[i].income[10] + arr[i].income[11]);
    }
}
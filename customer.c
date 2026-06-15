#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "customer.h"

CustomerNode* customerRoot = NULL;

// Utility
static int height(CustomerNode* n) {
    return n ? n->height : 0;
}

static int max(int a, int b) {
    return (a > b) ? a : b;
}

// Create Node
CustomerNode* newCustomerNode(Customer c) {
    CustomerNode* node = malloc(sizeof(CustomerNode));
    node->data = c;
    node->height = 1;
    node->left = node->right = NULL;
    return node;
}

// Rotations
static CustomerNode* rightRotate(CustomerNode* y) {
    CustomerNode* x = y->left;
    y->left = x->right;
    x->right = y;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

static CustomerNode* leftRotate(CustomerNode* x) {
    CustomerNode* y = x->right;
    x->right = y->left;
    y->left = x;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

static int getBalance(CustomerNode* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

// INSERT
CustomerNode* insertCustomer(CustomerNode* root, Customer c) {
    if (!root) return newCustomerNode(c);

    if (c.accountID < root->data.accountID)
        root->left = insertCustomer(root->left, c);
    else if (c.accountID > root->data.accountID)
        root->right = insertCustomer(root->right, c);
    else
        return root;

    root->height = 1 + max(height(root->left), height(root->right));

    int balance = getBalance(root);

    // rotations
    if (balance > 1 && c.accountID < root->left->data.accountID)
        return rightRotate(root);

    if (balance < -1 && c.accountID > root->right->data.accountID)
        return leftRotate(root);

    if (balance > 1 && c.accountID > root->left->data.accountID) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && c.accountID < root->right->data.accountID) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// SEARCH
CustomerNode* searchCustomer(CustomerNode* root, int id) {
    if (!root || root->data.accountID == id)
        return root;

    if (id < root->data.accountID)
        return searchCustomer(root->left, id);

    return searchCustomer(root->right, id);
}

// DISPLAY (INORDER)
void displayCustomers(CustomerNode* root) {
    if (!root) return;
    displayCustomers(root->left);

    printf("\nID:%d Name:%s Balance:%.2f Spent:%.2f\n",
           root->data.accountID,
           root->data.name,
           root->data.balance,
           root->data.totalSpent);

    displayCustomers(root->right);
}

void collectCustomers(CustomerNode* root, Customer arr[], int* n){
    if(!root) return;

    collectCustomers(root->left, arr, n);

    arr[*n] = root->data;
    (*n)++;

    collectCustomers(root->right, arr, n);
}

int partitionCust(Customer arr[], int low, int high, CustComparator cmp){
    Customer pivot = arr[high];
    int i = low - 1;

    for(int j = low; j < high; j++){
        if(cmp(arr[j], pivot)){
            i++;
            Customer temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    Customer temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;

    return i+1;
}

void quickSortCust(Customer arr[], int low, int high, CustComparator cmp){
    if(low < high){
        int pi = partitionCust(arr, low, high, cmp);
        quickSortCust(arr, low, pi - 1, cmp);
        quickSortCust(arr, pi + 1, high, cmp);
    }
}

int cmpExpense(Customer a, Customer b){
    return a.totalSpent > b.totalSpent;
}

int cmpPincode(Customer a, Customer b){
    return a.pincode < b.pincode;
}

void displayByExpense(CustomerNode* root){
    Customer arr[100];
    int n = 0;

    collectCustomers(root, arr, &n);

    quickSortCust(arr, 0, n-1, cmpExpense);

    printf("\n--- Customers by Expenses ---\n");
    for(int i=0;i<n;i++){
        printf("ID:%d Name:%s Spent:%.2f\n",
            arr[i].accountID,
            arr[i].name,
            arr[i].totalSpent);
    }
}

void displayByPincodeSorted(CustomerNode* root){
    Customer arr[100];
    int n = 0;

    collectCustomers(root, arr, &n);

    quickSortCust(arr, 0, n-1, cmpPincode);

    printf("\n--- Customers by Pincode ---\n");
    for(int i=0;i<n;i++){
        printf("Pin:%d ID:%d Name:%s\n",
            arr[i].pincode,
            arr[i].accountID,
            arr[i].name);
    }
}

// RANGE SEARCH
void rangeSearch(CustomerNode* root, int B1, int B2) {
    if (!root) return;

    if (B1 < root->data.accountID)
        rangeSearch(root->left, B1, B2);

    if (B1 <= root->data.accountID && root->data.accountID <= B2)
        printf("ID:%d Name:%s\n", root->data.accountID, root->data.name);

    if (B2 > root->data.accountID)
        rangeSearch(root->right, B1, B2);
}

// FILE SAVE
void saveCustomers(CustomerNode* root, FILE* fp){
    if(!root){
        return;
    }

    saveCustomers(root->left, fp);

    fprintf(fp, "%d,\"%s\",\"%s\",\"%s\",%d,\"%s\",%.2f,%.2f\n",
        root->data.accountID,
        root->data.name,
        root->data.aadhaar,
        root->data.address,
        root->data.pincode,
        root->data.contact,
        root->data.balance,
        root->data.totalSpent
    );

    saveCustomers(root->right, fp);
}

// FILE LOAD
CustomerNode* loadCustomers(CustomerNode* root, FILE* fp){
    Customer c;

    while(fscanf(fp,
        "%d,\"%[^\"]\",\"%[^\"]\",\"%[^\"]\",%d,\"%[^\"]\",%f,%f\n",
        &c.accountID,
        c.name,
        c.aadhaar,
        c.address,
        &c.pincode,
        c.contact,
        &c.balance,
        &c.totalSpent) == 8)
    {
        c.pendingOrders = NULL;
        c.completedOrders = NULL;

        root = insertCustomer(root, c);
    }

    return root;
}

//Delete
static CustomerNode* minNode(CustomerNode* node){
    while(node && node->left)
        node = node->left;
    return node;
}

CustomerNode* deleteCustomerNode(CustomerNode* root, int id){
    if(!root) return root;

    if(id < root->data.accountID)
        root->left = deleteCustomerNode(root->left, id);

    else if(id > root->data.accountID)
        root->right = deleteCustomerNode(root->right, id);

    else{
        // 0 or 1 child
        if(!root->left || !root->right){
            CustomerNode* temp = root->left ? root->left : root->right;

            if(!temp){
                free(root);
                return NULL;
            } else{
                *root = *temp;
                free(temp);
            }
        }
        // 2 children
        else{
            CustomerNode* temp = minNode(root->right);
            root->data = temp->data;
            root->right = deleteCustomerNode(root->right, temp->data.accountID);
        }
    }

    // update height
    root->height = 1 + max(height(root->left), height(root->right));

    int balance = getBalance(root);

    // rotations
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
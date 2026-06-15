#ifndef STORE_H
#define STORE_H

#include "order.h"

// Inventory
typedef struct Item {
    int itemID;
    char name[100];
    int quantity;
    float price;
    struct Item* next;
} Item;

// Store data
typedef struct Store {
    int id;
    int pincode;
    Item* inventory;
    Order* orders;
} Store;

// AVL Node
typedef struct StoreNode {
    Store data;
    int height;
    struct StoreNode *left, *right;
} StoreNode;

extern StoreNode* storeRoot;

// AVL operations
StoreNode* insertStore(StoreNode*, Store);
StoreNode* searchStore(StoreNode*, int);

// Inventory
void addItem(int storeID, int itemID, int qty, float price);
int checkInventory(Store*, int itemID, int qty);
void reduceInventory(Store*, int itemID, int qty);
float findPrice(Store*, int itemID, int qty);

// Store helpers
int getStorePincode(int storeID);

// Core logic
Store* findBestStore(int customerPin, int itemID, int qty);

// Display
void displayStores(StoreNode*);

// File handling
void saveStores(StoreNode*, FILE*);
void saveInventory(StoreNode*, FILE*);
StoreNode* loadStores(StoreNode*, FILE*);
void loadInventory(FILE* fp);
#endif
#ifndef RIDER_H
#define RIDER_H

#include "store.h"

// Rider structure
typedef struct Rider {
    char name[50];
    int id;
    int pincode;
    int dark_store_id;
    double income[12];
    int available;
    int completedLastMonth;
} Rider;

// AVL Node
typedef struct RiderNode {
    Rider data;
    int height;
    struct RiderNode *left, *right;
} RiderNode;

extern RiderNode* riderRoot;

// CRUD operations
RiderNode* insertRider(RiderNode*, Rider);
RiderNode* deleteRiderNode(RiderNode*, int);
RiderNode* searchRider(RiderNode*, int);

// Assignment logic
int assignNearestStore(int pincode);

// Find riders
Rider* findAvailableRider(RiderNode*, int storeID);
Rider* findNearestRider(RiderNode*, int storeID);

// Display
void displayRiders(RiderNode*);

// Traversal helpers for sorting
void collectRiders(RiderNode*, Rider[], int*);

// Comparators
typedef int (*Comparator)(Rider, Rider);
void collectRiders(RiderNode*, Rider[], int*);
int partition(Rider arr[], int low, int high, Comparator cmp);
void quickSort(Rider arr[], int low, int high, Comparator cmp);
int cmpEarnings(Rider a, Rider b);
int cmpOrders(Rider a, Rider b);
int cmpPincodeEarnings(Rider a, Rider b);
void displayByEarnings(RiderNode* root);
void displayByOrders(RiderNode* root);
void displayByPincodeEarnings(RiderNode* root);

// File handling
void saveRiders(RiderNode*, FILE*);
RiderNode* loadRiders(RiderNode*, FILE*);


#endif
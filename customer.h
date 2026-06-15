#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "order.h"

typedef struct Customer {
    char name[50];
    char aadhaar[20];
    char address[100];
    int pincode;
    char contact[15];
    int accountID;
    float balance;
    float totalSpent;

    Order* pendingOrders;
    Order* completedOrders;
} Customer;

typedef struct CustomerNode {
    Customer data;
    int height;
    struct CustomerNode *left, *right;
} CustomerNode;

extern CustomerNode* customerRoot;

// CRUD
CustomerNode* insertCustomer(CustomerNode*, Customer);
CustomerNode* deleteCustomerNode(CustomerNode*, int);
CustomerNode* searchCustomer(CustomerNode*, int);

// display
void displayCustomers(CustomerNode*);
typedef int (*CustComparator)(Customer, Customer);
void quickSortCust(Customer arr[], int low, int high, CustComparator cmp);
int partitionCust(Customer arr[], int low, int high, CustComparator cmp);
int cmpExpense(Customer a, Customer b);
int cmpPincode(Customer a, Customer b);
void displayByExpense(CustomerNode*);
void displayByPincodeSorted(CustomerNode*);
void rangeSearch(CustomerNode*, int, int);

// file handling
void saveCustomers(CustomerNode*, FILE*);
CustomerNode* loadCustomers(CustomerNode*, FILE*);

#endif
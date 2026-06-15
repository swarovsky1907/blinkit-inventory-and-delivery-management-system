#ifndef ORDER_H
#define ORDER_H
#include <time.h>

// Order structure
typedef struct Order {
    int orderID;
    int riderID;
    int storeID;
    int itemID;
    int quantity;
    float amount;
    int status; // 0 = pending, 1 = completed
    time_t timestamp;
    struct Order* next;
} Order;

// global order counter
extern int nextOrderID;

// create & manage orders
Order* createOrder(int itemID, int qty);
Order* addOrder(Order* head, Order* newOrder);
Order* removeOrder(int orderID, Order** orders);

// core operations
void placeOrder();
void deliverOrder();

// display
void displayOrders(Order* head);

int getItemID(char name[]);
void addItemCatalog(int id, char name[]);
#endif
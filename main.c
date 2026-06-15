#include <stdio.h>
#include <stdlib.h>
#include "customer.h"
#include "rider.h"
#include "store.h"
#include "order.h"
#include "distance.h"

void loadAllData() {
    FILE *fc = fopen("customers.csv", "r");
    if(fc){
        customerRoot = loadCustomers(customerRoot, fc);
        fclose(fc);
    }

    FILE *fr = fopen("riders.csv", "r");
    if(fr){
        riderRoot = loadRiders(riderRoot, fr);
        fclose(fr);
    }

    FILE *fs = fopen("stores.csv", "r");
    if(fs){
        storeRoot = loadStores(storeRoot, fs);
        fclose(fs);
    }

    FILE *fi = fopen("inventory.csv", "r");
    if(fi){
        loadInventory(fi);
        fclose(fi);
    }
}

void saveAllData() {
    FILE *fc = fopen("customers.csv", "w");
    if(fc){
        saveCustomers(customerRoot, fc);
        fclose(fc);
    } else {
        printf("Error opening customers file\n");
    }

    FILE *fr = fopen("riders.csv", "w");
    if(fr){
        saveRiders(riderRoot, fr);
        fclose(fr);
    } else {
        printf("Error opening riders file\n");
    }

    FILE *fs = fopen("stores.csv", "w");
    if(fs){
        saveStores(storeRoot, fs);
        fclose(fs);
    } else {
        printf("Error opening stores file\n");
    }

    FILE *fi = fopen("inventory.csv", "w");
    if (fi)
    {
        saveInventory(storeRoot, fi);
        fclose(fi);
    }else
    {
        printf("Error opening inventory file\n");
    }

    printf("Data saved successfully!\n");
}

// ---------------- CUSTOMER INPUT ----------------
Customer inputCustomer() {
    Customer c;

    printf("Enter Name: ");
    scanf("%s", c.name);

    printf("Enter Aadhaar: ");
    scanf("%s", c.aadhaar);

    printf("Enter Address: ");
    scanf(" %[^\n]", c.address);

    printf("Enter Pincode: ");
    scanf("%d", &c.pincode);

    printf("Enter Contact: ");
    scanf("%s", c.contact);

    printf("Enter Account ID: ");
    scanf("%d", &c.accountID);

    printf("Enter Balance: ");
    scanf("%f", &c.balance);

    c.totalSpent = 0;
    c.pendingOrders = NULL;
    c.completedOrders = NULL;

    return c;
}

// ---------------- RIDER INPUT ----------------
Rider inputRider() {
    Rider r;

    printf("Enter Rider ID: ");
    scanf("%d", &r.id);

    printf("Enter Name: ");
    scanf("%s", r.name);

    printf("Enter Pincode: ");
    scanf("%d", &r.pincode);

    r.available = 1;
    r.completedLastMonth = 0;

    for (int i = 0; i < 12; i++)
        r.income[i] = 0;

    r.dark_store_id = assignNearestStore(r.pincode);

    return r;
}

// ---------------- STORE INPUT ----------------
Store inputStore() {
    Store s;

    printf("Enter Store ID: ");
    scanf("%d", &s.id);

    printf("Enter Pincode: ");
    scanf("%d", &s.pincode);

    s.inventory = NULL;
    s.orders = NULL;

    return s;
}

// ---------------- MAIN ----------------
int main() {

    int ch;
    loadAllData();

    // Sample distance setup
    addPincode(400001);
    addPincode(400002);
    addPincode(400003);

    setDistance(400001, 400002, 5);
    setDistance(400002, 400003, 3);
    setDistance(400001, 400003, 8);

    addItemCatalog(3, "Eggs");
    addItemCatalog(2, "Bread");
    addItemCatalog(1, "Milk");

    while (1) {
        printf("\n===== BLINKIT SYSTEM =====\n");
        printf("1. Register Customer\n");
        printf("2. Update Customer\n");
        printf("3. Delete Customer\n");
        printf("4. Display Customers\n");
        printf("5. Register Rider\n");
        printf("6. Delete Rider\n");
        printf("7. Display Riders\n");
        printf("8. Add Store\n");
        printf("9. Add Inventory\n");
        printf("10. Place Order\n");
        printf("11. Deliver Order\n");
        printf("12. Range Search Customers\n");
        printf("13. Exit\n");

        scanf("%d", &ch);

        switch (ch)
        {
        // ---------------- CUSTOMER ----------------
        case 1: {
                Customer c = inputCustomer();
                customerRoot = insertCustomer(customerRoot, c);
                saveAllData();
                printf("Customer Registered!\n");
                break;
        }

        case 2: {
                int id;
                printf("Enter Account ID: ");
                scanf("%d", &id);

                CustomerNode* node = searchCustomer(customerRoot, id);
                if (node) {
                    printf("Enter new name: ");
                    scanf("%s", node->data.name);

                    printf("Enter new balance: ");
                    scanf("%f", &node->data.balance);
                    saveAllData();
                    printf("Updated!\n");
                } else {
                    printf("Customer not found!\n");
                }
                break;
        }

        case 3: {
                int id;
                printf("Enter Customer ID:");
                scanf("%d", &id);
                customerRoot = deleteCustomerNode(customerRoot, id);
                saveAllData();
                printf("Deleted!\n");
                break;
        }

        case 4: {
                char opt;
                printf("a. By Expenses\nb. By Pincode\n");
                scanf(" %c", &opt);

                if (opt == 'a') {
                    displayByExpense(customerRoot);
                } else {
                    displayByPincodeSorted(customerRoot);
                }
                break;
        }

            // ---------------- RIDER ----------------
        case 5: {
                Rider r = inputRider();
                riderRoot = insertRider(riderRoot, r);
                saveAllData();
                printf("Rider Registered!\n");
                break;
        }

        case 6: {
                int id;
                scanf("%d", &id);
                riderRoot = deleteRiderNode(riderRoot, id);
                saveAllData();
                printf("Deleted!\n");
                break;
        }

        case 7:
            {
                char opt;
                printf("a. By Earnings (Last 3 Months)\nb. By Orders (Last Month)\nc. By Pincode + Earnings\n");
                scanf(" %c", &opt);

                if (opt == 'a') {
                    displayByEarnings(riderRoot);
                } else if (opt == 'b')
                {
                    displayByOrders(riderRoot);
                }
                else
                {
                    displayByPincodeEarnings(riderRoot);
                }

                break;
            }


            // ---------------- STORE ----------------
        case 8: {
                Store s = inputStore();
                storeRoot = insertStore(storeRoot, s);
                saveAllData();
                printf("Store Added!\n");
                break;
        }

        case 9: {
                int sid, qty;
                float price;
                char itemName[50];

                printf("Enter StoreID: ");
                scanf("%d", &sid);

                printf("Enter Item Name: ");
                scanf(" %[^\n]", itemName);

                int itemID = getItemID(itemName);

                if(itemID == -1){
                    printf("Item not found!\n");
                    break;
                }

                printf("Enter Quantity and Price: ");
                scanf("%d %f", &qty, &price);

                addItem(sid, itemID, qty, price);
                saveAllData();
                break;
        }

            // ---------------- ORDER ----------------
        case 10:
            placeOrder();
            break;

        case 11:
            deliverOrder();
            break;

            // ---------------- RANGE SEARCH ----------------
        case 12: {
                int b1, b2;
                printf("Enter range: ");
                scanf("%d %d", &b1, &b2);

                rangeSearch(customerRoot, b1, b2);
                break;
        }

            // ---------------- EXIT ----------------
        case 13:
            saveAllData();
            printf("Data Saved. Exiting...\n");
            exit(0);

        default:
            {
                printf("Invalid Input");
            }
        }
    }
}
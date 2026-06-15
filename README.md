# Blinkit Inventory & Delivery Management System

A C-based implementation of Blinkit's **Thin Inventory-led Delivery Model** using **AVL Trees** for efficient data management and **CSV-based file persistence**.

The system manages customers, delivery riders, dark stores, inventories, and order processing while supporting efficient search, insertion, deletion, and range queries with **O(log n)** average complexity.

---

## Features

### Customer Database

* Register, update and delete customers
* Store customer details:

  * Name
  * Aadhaar Number
  * Address & Pincode
  * Contact Number
  * Blinkit Account ID
  * Account Balance
* Maintain:

  * Pending Orders
  * Completed Orders
* Display customers:

  * By expenses (descending)
  * By pincode
* Range search between two Blinkit Account IDs

---

### Delivery Rider Database

* Register and delete riders
* Automatically assign riders to the nearest dark store
* Store:

  * Rider ID
  * Name
  * Pincode
  * Assigned Dark Store
  * Availability Status
  * Monthly Income (last 12 months)
* Display riders:

  * By earnings in last 3 months
  * By orders completed in last month
  * By pincode and earnings

---

### Dark Store Database

* Register dark stores
* Store:

  * Store ID
  * Pincode
  * Inventory
  * Orders
* Manage inventory:

  * Add items
  * Update stock
  * Track prices
  * Reduce stock after orders

---

### Order Management

#### Place Order

* Customer places an order using Item ID and quantity.
* System:

  * Finds the nearest dark store with sufficient inventory
  * Assigns an available rider from the same store
  * If unavailable, assigns a rider from a nearby store
  * Updates inventory
  * Stores order timestamp

#### Deliver Order

* Customer pays the order amount
* Rider receives 10% commission
* Order status updated from pending to completed
* Customer spending statistics updated

---

## Data Structures Used

| Module                  | Data Structure |
| ----------------------- | -------------- |
| Customer Database       | AVL Tree       |
| Delivery Rider Database | AVL Tree       |
| Dark Store Database     | AVL Tree       |
| Inventory               | Linked List    |
| Orders                  | Linked List    |
| Distance Table          | 2D Linked List |
| Persistent Storage      | CSV Files      |

---

## File Persistence

The system supports persistent storage using CSV files.

Data is automatically:

* Saved to CSV files after modifications
* Loaded at startup
* Reconstructed into AVL Trees

---

## Project Structure

```text
main.c          -> Menu Driven Interface

customer.c/.h   -> Customer AVL Tree
rider.c/.h      -> Rider AVL Tree
store.c/.h      -> Dark Store AVL Tree & Inventory
order.c/.h      -> Order Management
distance.c/.h   -> Distance Table
```

---

## How to Run

```bash
gcc *.c -o blinkit
./blinkit
```

# ROMS - Restaurant Order Management System
DSA group project 
Zainab Fatima - 2025893
Zarghoon Shaukat - 2025906
Mariam Manan - 2025385 
Ahmed Ali - 2025078

# Restaurant Management System: Kitchen, Reports & Documentation

Part of the group Data Structures project (CS221). This module covers the kitchen
order flow, waiting list, staff rotation, sales reporting, and documentation.

## Build & run 
```bash
g++ -std=c++11 -Wall main.cpp login.cpp user.cpp menu_management.cpp orders_demo.cpp -o roms
./roms
```
On Windows run `roms.exe`. First run creates the accounts `admin/admin123`,
`cashier/cash123` and `kitchen/cook123`. Customers can register from the start screen.
Each role (Admin, Customer, Cashier, Kitchen) gets its own menu.


## Files
| File | Purpose |
|------|---------|
| `structures.h` | Kitchen queue, waiting list, staff rotation, table map |
| `report.h` | Sales report: sorting and `sales.txt` file handling |
| `main.cpp` | Menu-driven program |
| `sales.txt` | Created automatically when an order is served (`item,qty,price`) |
| `menu.h` | Menu management: item array, searching, sorting, category tree, `menu.txt` file handling |
| `menu_ui.h` | Menu-driven screen for menu management (`menuManagementScreen`) |
| `user.h` / `user.cpp` | User classes (Admin, Customer, Cashier, KitchenStaff) and `users.txt` |
| `login.h` / `login.cpp` | Login, register, logout, safe input helpers |
| `menu_management.h` / `.cpp` | Second menu module (`mm::Menu`): edit item, named category tree, `menu_items.txt` + `categories.txt` |
| `menu.txt` | Created when the menu is saved (`id,name,price,category`) |
| `orders.h` | Orders and billing: current order (linked list), recursive total, tax/discount, bill, undo stack, order history (doubly linked list), `orders.txt` file handling, send to kitchen |
| `orders_demo.cpp` | Demo of the orders module. Runs from the Admin menu, or on its own with `-DORDERS_DEMO_STANDALONE` |
| `orders.txt` | Created when order history is saved (`orderId,total,summary`) |


## Order status flow
`Pending → Preparing → Ready → Served`

1. New order goes into the kitchen queue (Pending).
2. "Start preparing" dequeues the oldest order (Preparing), assigned to the next cook.
3. "Mark Ready", then "Mark Served". Serving appends the sale to `sales.txt`.

## Data structures and Big-O

n = number of elements currently stored.

### 1. Kitchen queue (linked list, FIFO)
| Operation | Time | Space |
|-----------|------|-------|
| enqueue (rear pointer) | O(1) | O(1) |
| dequeue | O(1) | O(1) |
| display | O(n) | O(1) |

### 2. Waiting list (circular array queue, capacity 10)
| Operation | Time | Space |
|-----------|------|-------|
| enqueue | O(1) | O(1) |
| dequeue | O(1) | O(1) |
| display | O(n) | O(1) |

The circular array reuses freed slots using `(index + 1) % CAP`, so nothing is shifted.

### 3. Staff rotation (circular linked list)
| Operation | Time | Space |
|-----------|------|-------|
| addStaff | O(1) | O(1) |
| nextOnDuty | O(1) | O(1) |
| display | O(n) | O(1) |

### 4. Sales report
| Operation | Time | Space |
|-----------|------|-------|
| addSale (linear search for item) | O(n) | O(1) |
| Bubble sort by quantity sold | O(n²) average/worst, O(n) best | O(1) |
| Load `sales.txt` (L lines) | O(L · n) | O(n) |
| Append sale to file | O(1) | O(1) |

### 5. Table map (graph, adjacency matrix)
| Operation | Time | Space |
|-----------|------|-------|
| connect two tables | O(1) | O(V²) |
| BFS distance from kitchen | O(V²) | O(V) |

## Menu Management 
n = number of menu items, V = number of categories, L = lines in `menu.txt`.

### 6. Menu items (array, capacity 100)
| Operation | Time | Space |
|-----------|------|-------|
| add item (append to end) | O(1) + category path | O(1) |
| remove item (search + shift left) | O(n) | O(1) |
| update price | O(n) | O(1) |
| display all | O(n) | O(1) |

### 7. Searching
| Operation | Time | Space |
|-----------|------|-------|
| linear search by ID | O(n) | O(1) |
| linear search by name | O(n) | O(1) |
| binary search by ID / name | O(log n) | O(1) |

Binary search needs a sorted array. If the array is not already sorted by the right key, it is merge-sorted first (O(n log n)), and later searches are O(log n).

### 8. Sorting (by price or name)
| Algorithm | Time | Space |
|-----------|------|-------|
| Bubble sort | O(n²) average/worst, O(n) best | O(1) |
| Insertion sort | O(n²) average/worst, O(n) best | O(1) |
| Merge sort (recursive) | O(n log n) all cases | O(n) |

### 9. Category tree (first-child / next-sibling, recursion)
Example: `Menu → Food → Fast Food → Burger`

| Operation | Time | Space |
|-----------|------|-------|
| add category path | O(d · c) | O(d) |
| print tree with items (recursive) | O(V · n) | O(depth) |
| count / delete tree (recursive) | O(V) | O(depth) |

d = depth of the path, c = children per node.

### 10. File handling (`menu.txt`)
| Operation | Time | Space |
|-----------|------|-------|
| save menu | O(n) | O(1) |
| load menu | O(L) plus category paths | O(n) |

Each line is `id,name,price,category path`. The category tree is rebuilt from the paths when the file is loaded.


## Orders and Billing (Zarghoon)

Build and run the demo on its own:
```bash
g++ -std=c++11 -DORDERS_DEMO_STANDALONE orders_demo.cpp -o orders
./orders
```

In the full program the demo runs from the Admin menu ("Run orders demo").

n = number of items in the current order, M = number of menu items, H = number of orders in the history, L = lines in `orders.txt`.

Class names are `CustomerOrder` and `BillItemNode` because `structures.h` already uses `Order` and `OrderNode` for the kitchen queue.

### 11. Current order (singly linked list with head and tail pointers)
| Operation | Time | Space |
|-----------|------|-------|
| addItem (add at the end using tail) | O(1) | O(1) |
| display | O(n) | O(1) |
| summary (text of the order) | O(n) | O(n) |
| destructor (delete every node) | O(n) | O(1) |
| addFromMenu (linear search in the menu, then addItem) | O(M) | O(1) |
| sendToKitchen (one kitchen order per item) | O(n) | O(1) |

Each node copies the item's id, name and price from the menu, so old orders keep the price the customer paid.

### 12. Bill (recursion)
| Operation | Time | Space |
|-----------|------|-------|
| getTotal (recursive sum, base case = end of list) | O(n) | O(n) call stack |
| getDiscount, getTax, getGrandTotal | O(n) | O(n) call stack |
| printBill | O(n) | O(n) call stack |

Order of calculation: subtotal, minus discount, plus tax on the discounted amount. `TAX_RATE` (10%) and `DISCOUNT_RATE` (5%) are named constants.

### 13. Undo (stack built with a linked list)
| Operation | Time | Space |
|-----------|------|-------|
| push (inside addItem) | O(1) | O(1) |
| undoLast (pop, then find the previous node and unlink) | O(n) | O(1) |

### 14. Order history (doubly linked list)
| Operation | Time | Space |
|-----------|------|-------|
| addOrder (append at tail) | O(n) for the summary and total, O(1) to link | O(n) |
| back / forward | O(1) | O(1) |
| showCurrent | O(1) | O(1) |

### 15. File handling (`orders.txt`)
| Operation | Time | Space |
|-----------|------|-------|
| saveToFile | O(H) | O(1) |
| loadFromFile | O(L) | O(H) |

Each line is `orderId,total,summary`. The history list is rebuilt from the lines when the file is loaded.

## Notes
- Bubble sort is used because it is covered in the course; it is fine for a small menu.
- The graph and circular linked list are the optional parts from the task list.
- Capacity limits: waiting list 10, active orders 50, menu items in report 100.
- Menu capacity limit: 100 items. Commas in item names and categories are replaced with spaces so `menu.txt` stays valid.
- Three sorting algorithms are included (bubble, insertion, merge) so their speeds can be compared.
- Binary search by ID works because new IDs always increase, so the array stays sorted by ID after adding items.

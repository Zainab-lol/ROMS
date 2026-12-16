// main.cpp - ROMS: Restaurant Order Management System (whole group project)
//
// Every module is used here:
//   user.h / user.cpp                 -> users, roles, users.txt            (Login screen, Admin > users)
//   login.h / login.cpp               -> login, register, input helpers     (start screen)
//   structures.h                      -> kitchen queue, waiting list, staff rotation, table map
//   report.h                          -> sales report + sales.txt
//   menu.h / menu_ui.h                -> Mariam's menu (MenuManager) + its screen, menu.txt
//   menu_management.h / .cpp          -> Member 2's menu (mm::Menu): edit item, named category tree
//   orders.h / orders_demo.cpp        -> customer order (linked list + undo stack), bill, demo
//
// Build:  g++ -std=c++11 -Wall main.cpp login.cpp user.cpp menu_management.cpp orders_demo.cpp -o roms
#include "structures.h"
#include "report.h"
#include "menu.h"
#include "menu_ui.h"
#include "menu_management.h"
#include "orders.h"
#include "user.h"
#include "login.h"

const string SALES_FILE       = "sales.txt";
const string USERS_FILE       = "users.txt";
const string MM_MENU_FILE     = "menu_items.txt";   // mm::Menu items  (id|name|category|price)
const string MM_CATEGORY_FILE = "categories.txt";   // mm::Menu tree   (parent|child)

const int MAX_ACTIVE = 50;
const int FIRST_TABLE = 1, LAST_TABLE = 7;          // TableMap: 0 = kitchen, 1..7 = tables

// ---------- everything the restaurant keeps while the program runs ----------
struct Restaurant {
    KitchenQueue  kitchen;            // Pending orders (queue)
    WaitingList   waiting;            // customers waiting for a table (circular queue)
    StaffRotation staff;              // cooks (circular linked list)
    TableMap      tables;             // floor plan (graph)
    MenuManager   menu;               // main menu used for ordering (Mariam)
    mm::Menu      menu2;              // Member 2's menu module
    Order active[MAX_ACTIVE];         // orders Preparing / Ready
    int activeCount = 0;
    int nextOrderId = 1;
};
int findActive(Restaurant& r, int id) {               // O(n)
    for (int i = 0; i < r.activeCount; i++) if (r.active[i].id == id) return i;
    return -1;
}
void removeActive(Restaurant& r, int idx) {           // O(n) shift left
    for (int i = idx; i < r.activeCount - 1; i++) r.active[i] = r.active[i + 1];
    r.activeCount--;
}

int readPositiveInt(const string& prompt) {
    while (true) {
        int x = readInt(prompt);
        if (x > 0) return x;
        cout << "Please enter a number greater than 0.\n";
    }
}

int readTable() {
    while (true) {
        int t = readInt("Table number (" + to_string(FIRST_TABLE) + "-" + to_string(LAST_TABLE) + "): ");
        if (t >= FIRST_TABLE && t <= LAST_TABLE) return t;
        cout << "No such table.\n";
    }
}

void takeOrder(Restaurant& r) {
    if (r.menu.size() == 0) { cout << "The menu is empty.\n"; return; }
    int table = readTable();
    CustomerOrder order;
    while (true) {
        cout << "\n--- Order for table " << table << " ---\n"
             << "1. Add item\n2. Undo last item\n3. View bill\n4. Confirm and send to kitchen\n0. Cancel order\n";
        int c = readInt("Choice: ");
        if (c == 1) {
            r.menu.display();
            int id = readInt("Item ID: ");
            int qty = readPositiveInt("Quantity: ");
            if (addFromMenu(order, r.menu, id, qty)) cout << "Added.\n";
            else cout << "No item with that ID.\n";
        }
        else if (c == 2) {
            if (order.undoLast()) cout << "Last item removed.\n";
            else cout << "Nothing to undo.\n";
        }
        else if (c == 3) {
            if (order.isEmpty()) cout << "  (order is empty)\n"; else order.printBill();
        }
        else if (c == 4) {
            if (order.isEmpty()) { cout << "Add at least one item first.\n"; continue; }
            order.printBill();
            int n = order.sendToKitchen(r.kitchen, table, r.nextOrderId);
            cout << n << " kitchen order(s) added as Pending.\n";
            return;                           // order's destructor frees the list
        }
        else if (c == 0) { cout << "Order cancelled.\n"; return; }
        else cout << "Invalid choice.\n";
    }
}

// ================= Kitchen (structures.h + report.h) =================

void startPreparing(Restaurant& r) {
    if (r.kitchen.isEmpty()) cout << "No pending orders.\n";
    else if (r.activeCount == MAX_ACTIVE) cout << "Too many orders in progress.\n";
    else {
        Order o = r.kitchen.dequeue();
        o.status = PREPARING;
        r.active[r.activeCount++] = o;
        cout << "Order #" << o.id << " (" << o.item << ") is now Preparing. Cook: "
             << r.staff.nextOnDuty() << "\n";
    }
}

void markReady(Restaurant& r) {
    int i = findActive(r, readInt("Order id: "));
    if (i == -1 || r.active[i].status != PREPARING) cout << "No such order in Preparing.\n";
    else { r.active[i].status = READY; cout << "Order #" << r.active[i].id << " is Ready.\n"; }
}

void markServed(Restaurant& r) {
    int i = findActive(r, readInt("Order id: "));
    if (i == -1 || r.active[i].status != READY) cout << "No such order in Ready.\n";
    else {
        r.active[i].status = SERVED;
        SalesReport::saveSale(SALES_FILE, r.active[i]);
        cout << "Order #" << r.active[i].id << " Served and recorded.\n";
        removeActive(r, i);
    }
}

void viewInProgress(Restaurant& r) {
    if (r.activeCount == 0) cout << "  (nothing in progress)\n";
    for (int i = 0; i < r.activeCount; i++)
        cout << "  #" << r.active[i].id << " | Table " << r.active[i].table << " | "
             << r.active[i].item << " x" << r.active[i].qty << " | "
             << statusName(r.active[i].status) << "\n";
}

void addToWaitingList(Restaurant& r) {
    WaitingCustomer c;
    c.name = readLine("Customer name: ");
    c.partySize = readPositiveInt("Party size: ");
    if (r.waiting.enqueue(c)) cout << "Added to waiting list.\n";
    else cout << "Waiting list is full.\n";
}

void seatNext(Restaurant& r) {
    WaitingCustomer c;
    if (r.waiting.dequeue(c)) cout << "Seat " << c.name << " (party of " << c.partySize << ").\n";
    else cout << "Nobody is waiting.\n";
}

void salesReport() {
    SalesReport rep;
    rep.loadFromFile(SALES_FILE);
    rep.sortByQty();
    rep.print();
}

// ================= Member 2 menu (menu_management.h / .cpp) =================

// Copies Mariam's menu into mm::Menu. A path "Food/Fast Food/Burger" becomes
// Menu -> Food -> Fast Food -> Burger in mm::Menu's tree. Time: O(n * d * V)
void importIntoMenu2(MenuManager& from, mm::Menu& to) {
    for (int i = 0; i < from.size(); i++) {
        const MenuItem& it = from.at(i);
        stringstream ss(it.category);
        string part, parent = "Menu";
        while (getline(ss, part, '/')) {
            to.addCategory(parent, part);     // false if it already exists: that's fine
            parent = part;
        }
        to.addItem(it.name, parent, it.price);
    }
}

void menu2Screen(mm::Menu& m) {
    int c;
    do {
        cout << "\n===== MENU EDITOR (menu_management) =====\n"
             << "1.  View all items\n"
             << "2.  View category tree (recursive)\n"
             << "3.  Add item\n"
             << "4.  Edit item\n"
             << "5.  Delete item\n"
             << "6.  Add category\n"
             << "7.  Linear search by ID\n"
             << "8.  Linear search by name\n"
             << "9.  Binary search by ID\n"
             << "10. Bubble sort by price\n"
             << "11. Insertion sort by name\n"
             << "12. Merge sort by price\n"
             << "13. Merge sort by ID\n"
             << "14. Save (" << MM_MENU_FILE << ", " << MM_CATEGORY_FILE << ")\n"
             << "0.  Back\n";
        c = readInt("Choice: ");
        if (c == 1) m.displayAll();
        else if (c == 2) m.displayCategoryTree();
        else if (c == 3 || c == 4) {
            int id = (c == 4) ? readInt("Item ID: ") : 0;
            if (c == 4 && m.getItemById(id) == nullptr) { cout << "No such item.\n"; continue; }
            string name = readLine("Name: ");
            string cat  = readLine("Category name: ");
            double price = readDouble("Price: ");
            if (name.empty() || cat.empty() || price < 0) { cout << "Invalid input.\n"; continue; }
            if (c == 3) {
                int newId = m.addItem(name, cat, price);
                if (newId != -1) cout << "Added with ID " << newId << ".\n";
            } else if (m.editItem(id, name, cat, price)) cout << "Item updated.\n";
        }
        else if (c == 5) { if (m.deleteItem(readInt("Item ID: "))) cout << "Deleted.\n"; else cout << "No such item.\n"; }
        else if (c == 6) {
            string parent = readLine("Parent category (e.g. Menu): ");
            string name = readLine("New category name: ");
            if (m.addCategory(parent, name)) cout << "Category added.\n";
            else cout << "Could not add (parent missing, name exists, or parent full).\n";
        }
        else if (c >= 7 && c <= 9) {
            int idx;
            if (c == 7)      idx = m.linearSearchById(readInt("Item ID: "));
            else if (c == 8) idx = m.linearSearchByName(readLine("Item name: "));
            else             idx = m.binarySearchById(readInt("Item ID: "));
            if (idx == -1) cout << "Not found.\n";
            else cout << "Found at position " << idx << ".\n";
        }
        else if (c == 10) { m.bubbleSortByPrice();   m.displayAll(); }
        else if (c == 11) { m.insertionSortByName(); m.displayAll(); }
        else if (c == 12) { m.mergeSortByPrice();    m.displayAll(); }
        else if (c == 13) { m.mergeSortById();       m.displayAll(); }
        else if (c == 14) {
            if (m.saveToFile(MM_MENU_FILE, MM_CATEGORY_FILE)) cout << "Saved.\n";
            else cout << "Could not save.\n";
        }
        else if (c != 0) cout << "Invalid choice.\n";
    } while (c != 0);
}

// ================= Users (user.h / user.cpp) =================

void userScreen(UserManager& users, Login& login) {
    int c;
    do {
        cout << "\n===== USER MANAGEMENT =====\n"
             << "1. View all users\n2. Add user\n3. Delete user\n0. Back\n";
        c = readInt("Choice: ");
        if (c == 1) users.displayAll();
        else if (c == 2) {
            string name = readLine("Username: ");
            string pass = readLine("Password: ");
            int role = readInt("Role (1 = Admin, 2 = Customer, 3 = Cashier, 4 = Kitchen): ");
            if (users.addUser(name, pass, role)) { users.saveToFile(USERS_FILE); cout << "User added.\n"; }
            else cout << "Could not add (empty, taken, '|' used, bad role, or list full).\n";
        }
        else if (c == 3) {
            int res = users.deleteUser(readLine("Username to delete: "),
                                       login.getCurrentUser()->getUsername());
            if (res == 0) { users.saveToFile(USERS_FILE); cout << "Deleted.\n"; }
            else if (res == 1) cout << "No such user.\n";
            else cout << "You cannot delete yourself.\n";
        }
        else if (c != 0) cout << "Invalid choice.\n";
    } while (c != 0);
}

// ================= Role menus =================

enum Action {
    A_VIEW_MENU, A_VIEW_TREE, A_TAKE_ORDER, A_VIEW_PENDING, A_START_PREP, A_MARK_READY,
    A_MARK_SERVED, A_IN_PROGRESS, A_WAIT_ADD, A_WAIT_SEAT, A_WAIT_VIEW, A_STAFF,
    A_SALES, A_TABLE_MAP, A_MENU_MGMT, A_MENU2, A_USERS, A_DEMO
};

struct Option { Action act; const char* label; };

const Option ADMIN_OPTS[] = {
    {A_TAKE_ORDER, "Take order from menu"},           {A_VIEW_PENDING, "View pending kitchen orders"},
    {A_START_PREP, "Start preparing next order"},     {A_MARK_READY, "Mark order Ready"},
    {A_MARK_SERVED, "Mark order Served (saves to sales.txt)"}, {A_IN_PROGRESS, "View orders in progress"},
    {A_WAIT_ADD, "Add customer to waiting list"},     {A_WAIT_SEAT, "Seat next customer"},
    {A_WAIT_VIEW, "View waiting list"},               {A_STAFF, "Kitchen staff rotation"},
    {A_SALES, "Daily sales report (most sold first)"},{A_TABLE_MAP, "Table map: distance from kitchen"},
    {A_MENU_MGMT, "Menu management"},                 {A_MENU2, "Menu editor (edit items, category file)"},
    {A_USERS, "User management"},                     {A_DEMO, "Run orders demo"}
};
const Option CUSTOMER_OPTS[] = {
    {A_VIEW_MENU, "View menu"}, {A_VIEW_TREE, "View menu by category"},
    {A_TAKE_ORDER, "Place an order"}, {A_WAIT_ADD, "Join the waiting list"}, {A_WAIT_VIEW, "View waiting list"}
};
const Option CASHIER_OPTS[] = {
    {A_VIEW_MENU, "View menu"}, {A_TAKE_ORDER, "Take order from menu"},
    {A_IN_PROGRESS, "View orders in progress"}, {A_MARK_SERVED, "Mark order Served (saves to sales.txt)"},
    {A_WAIT_ADD, "Add customer to waiting list"}, {A_WAIT_SEAT, "Seat next customer"},
    {A_WAIT_VIEW, "View waiting list"}, {A_SALES, "Daily sales report"}, {A_TABLE_MAP, "Table map"}
};
const Option KITCHEN_OPTS[] = {
    {A_VIEW_PENDING, "View pending orders"}, {A_START_PREP, "Start preparing next order"},
    {A_MARK_READY, "Mark order Ready"}, {A_IN_PROGRESS, "View orders in progress"},
    {A_STAFF, "Staff rotation / next on duty"}
};

void runAction(Action a, Restaurant& r, UserManager& users, Login& login) {
    switch (a) {
        case A_VIEW_MENU:    r.menu.display(); break;
        case A_VIEW_TREE:    r.menu.displayTree(); break;
        case A_TAKE_ORDER:   takeOrder(r); break;
        case A_VIEW_PENDING: r.kitchen.display(); break;
        case A_START_PREP:   startPreparing(r); break;
        case A_MARK_READY:   markReady(r); break;
        case A_MARK_SERVED:  markServed(r); break;
        case A_IN_PROGRESS:  viewInProgress(r); break;
        case A_WAIT_ADD:     addToWaitingList(r); break;
        case A_WAIT_SEAT:    seatNext(r); break;
        case A_WAIT_VIEW:    r.waiting.display(); break;
        case A_STAFF:        r.staff.display(); break;
        case A_SALES:        salesReport(); break;
        case A_TABLE_MAP:    r.tables.distancesFromKitchen(); break;
        case A_MENU_MGMT:    menuManagementScreen(r.menu); break;
        case A_MENU2:        menu2Screen(r.menu2); break;
        case A_USERS:        userScreen(users, login); break;
        case A_DEMO:         runOrdersDemo(); break;
    }
}

void roleMenu(Restaurant& r, UserManager& users, Login& login) {
    const Option* opts;
    int n;
    switch (login.getCurrentUser()->getRoleCode()) {
        case ROLE_ADMIN:   opts = ADMIN_OPTS;    n = sizeof(ADMIN_OPTS) / sizeof(Option);    break;
        case ROLE_CASHIER: opts = CASHIER_OPTS;  n = sizeof(CASHIER_OPTS) / sizeof(Option);  break;
        case ROLE_KITCHEN: opts = KITCHEN_OPTS;  n = sizeof(KITCHEN_OPTS) / sizeof(Option);  break;
        default:           opts = CUSTOMER_OPTS; n = sizeof(CUSTOMER_OPTS) / sizeof(Option); break;
    }
    while (true) {
        cout << "\n===== " << login.getCurrentUser()->getRoleName() << " MENU ("
             << login.getCurrentUser()->getUsername() << ") =====\n";
        for (int i = 0; i < n; i++)
            cout << (i + 1 < 10 ? " " : "") << i + 1 << ". " << opts[i].label << "\n";
        cout << " 0. Logout\n";
        int c = readInt("Choice: ");
        if (c == 0) { login.logout(); return; }
        if (c < 1 || c > n) { cout << "Invalid choice.\n"; continue; }
        runAction(opts[c - 1].act, r, users, login);
    }
}

// ================= Start-up data =================

void loadSampleMenu(MenuManager& menu) {
    menu.addItem("Chicken Corn Soup", 800, "Food/Starter");
    menu.addItem("Fish Crackers", 800, "Food/Starter");
    menu.addItem("Malai Botti Platter", 1000, "Food/Desi");
    menu.addItem("Paye (Mutton)", 3000, "Food/Desi");
    menu.addItem("Nihari (Beef)", 4000, "Food/Desi");
    menu.addItem("Kabuli Pulao", 1500, "Food/Desi");
    menu.addItem("Fish Karahi (Boneless)", 6500, "Food/Desi");
    menu.addItem("Anda Shami Burger", 550, "Food/Fast Food/Burger");
    menu.addItem("Chicken Biryani", 1500, "Food/Desi");
    menu.addItem("Meethi Lassi (Ispecial)", 500, "Drinks/Cold Drinks");
    menu.addItem("Peshwari Kehwa (Gudh)", 400, "Drinks/Hot Drinks");
    menu.addItem("Gulab Jamun", 150, "Desserts");
    menu.addItem("Rabri", 350, "Desserts");
    menu.addItem("Roghani Naan", 80, "Food/Desi");
    menu.addItem("Roti", 100, "Food/Desi");
    menu.addItem("Jalebi", 500, "Desserts");
}

void saveAll(Restaurant& r, UserManager& users) {
    r.menu.saveToFile(MENU_FILE);
    r.menu2.saveToFile(MM_MENU_FILE, MM_CATEGORY_FILE);
    users.saveToFile(USERS_FILE);
}

int main() {
    // Restaurant is big (arrays), so keep it on the heap instead of the stack
    Restaurant* rp = new Restaurant;
    Restaurant& r = *rp;

    r.staff.addStaff("Ali");
    r.staff.addStaff("Sara");
    r.staff.addStaff("Usman");
    // sample floor plan: 0 = kitchen
    r.tables.connect(0, 1); r.tables.connect(0, 2); r.tables.connect(1, 3);
    r.tables.connect(2, 4); r.tables.connect(3, 5); r.tables.connect(4, 6); r.tables.connect(5, 7);

    if (!r.menu.loadFromFile(MENU_FILE)) loadSampleMenu(r.menu);              // first run
    if (!r.menu2.loadFromFile(MM_MENU_FILE, MM_CATEGORY_FILE)) importIntoMenu2(r.menu, r.menu2);

    UserManager users;
    users.loadFromFile(USERS_FILE);
    if (users.getCount() == 0) {                       // first run: default accounts
        users.addUser("admin", "admin123", ROLE_ADMIN);
        users.addUser("cashier", "cash123", ROLE_CASHIER);
        users.addUser("kitchen", "cook123", ROLE_KITCHEN);
        users.saveToFile(USERS_FILE);
        cout << "Created default accounts: admin/admin123, cashier/cash123, kitchen/cook123\n";
    }
    Login login(users);

    int choice;
    do {
        cout << "\n===== ROMS - Restaurant Order Management System =====\n"
             << "1. Login\n2. Register as customer\n0. Exit\n";
        choice = readInt("Choice: ");
        if (choice == 1) {
            if (login.attemptLogin() != nullptr) roleMenu(r, users, login);
        }
        else if (choice == 2) {
            if (login.registerCustomer()) users.saveToFile(USERS_FILE);
        }
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);

    saveAll(r, users);
    delete rp;
    cout << "Data saved. Goodbye.\n";
    return 0;
}

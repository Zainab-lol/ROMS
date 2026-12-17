// orders.h - Orders and Billing (Member: Zarghoon)

// ----- Include guard -----
//ORDERS_H is not defined yet so we use ifndef
#ifndef ORDERS_H
#define ORDERS_H


// because menu.h includes structures.h etc
#include "menu.h"

// =====================================================
// OrderNode: ONE box in the linked list. It stores one item of the order.
// =====================================================
class BillItemNode {
public:
    int id;            // item ID (same ID as in Mariam's menu)
    string name;       // item name, e.g. "Zinger Burger"
    double price;      // price of ONE piece (double = number with decimals)
    int qty;           // how many pieces the customer wants
    BillItemNode* next;   // pointer (variable that stores a memory address) to the next node

    // Constructor
    BillItemNode(int i, string n, double p, int q) {
        id = i;            
        name = n;
        price = p;
        qty = q;
        next = nullptr;    //theres no next node yet
    }
};

// One box of the undo stack. It remembers WHICH order node was added.
class UndoNode {
public:
    BillItemNode* item;   // the order node this entry points to
    UndoNode* next;       // the entry below it in the stack
    UndoNode(BillItemNode* i, UndoNode* n) {
        item = i;
        next = n;
    }
};

// rates are named constants so they are easy to change in one place
const double TAX_RATE = 0.10;        // 10% tax
const double DISCOUNT_RATE = 0.05;   // 5% discount

// =====================================================
// Order: the whole linked list (the full order of one customer).
// =====================================================
class CustomerOrder {
private:                   
    BillItemNode* head;       
    BillItemNode* tail; 
    UndoNode* undoTop;   // top of the stack (nullptr = stack is empty)

 double totalFrom(BillItemNode* node) {
        if (node == nullptr) return 0;     // base case: no node left, nothing to add
        return node->price * node->qty     // this node's cost
               + totalFrom(node->next);    // recursive call: total of the REST of the list
    }

public:

    CustomerOrder() {
        head = nullptr;
        tail = nullptr;
         undoTop = nullptr;
    }

   //Copying would make two orders share the same nodes and delete them twice, so I disabled copying
    CustomerOrder(const CustomerOrder&) = delete;
    CustomerOrder& operator=(const CustomerOrder&) = delete;

    // ---------- addItem: add one item at the END of the list ----------
    // Time: O(1) 
  
    void addItem(int id, string name, double price, int qty) {
        // "new" creates a node in heap memory (memory we control by hand,
        // it stays alive until we delete it). It returns the node's address.
        BillItemNode* node = new BillItemNode(id, name, price, qty);

        if (head == nullptr) {      // is the list empty?
            head = tail = node;     // then the new node is both first and last
        } else {
            tail->next = node;     // Link the old last node to the new node. 
                                    
            tail = node;            // the new node is now the last one
        }
         undoTop = new UndoNode(node, undoTop);   // push: new entry becomes the top. O(1)
    }

    bool isEmpty() const { return head == nullptr; }

    // ---------- sendToKitchen: copy every item into the kitchen queue ----------
    // Each item becomes one kitchen Order (status Pending). Time: O(n)
    // nextOrderId is a reference so the caller's counter really moves forward.
    int sendToKitchen(KitchenQueue& kitchen, int table, int& nextOrderId) const { //const so it wont modify customers linked list 
        int sent = 0;
        for (BillItemNode* cur = head; cur != nullptr; cur = cur->next) {
            Order o;
            o.id = nextOrderId++;
            o.table = table;
            o.item = cur->name;
            o.qty = cur->qty;
            o.price = cur->price;
            o.status = PENDING;
            kitchen.enqueue(o);
            sent++;
        }
        return sent; //sends the total number of items sent to kitchen
    }

    // ---------- display: print every item ----------
    // Time: O(n) we visit every node
    void display() {
        BillItemNode* cur = head;      
        while (cur != nullptr) {   
            cout << "  " << cur->name << " x" << cur->qty        // print current node's data
                 << " @ " << cur->price << endl;
            cur = cur->next;        // move to the next node
        }
    }

    // builds one line of text like "Zinger Burger x2; Cola x1". Time: O(n)

    string summary() {
        string s;
        BillItemNode* cur = head;  
        while (cur != nullptr) {
            if (!s.empty()) s += "; ";                       // separator between items
            s += cur->name + " x" + to_string(cur->qty);     // to_string turns a number into text
            cur = cur->next;     //"qty"
        }
        return s;
    }

 double getTotal() {
        return totalFrom(head);            // start the recursion at the first node
    }

    // discount amount = subtotal x discount rate. Time: O(n) (because of getTotal)
    double getDiscount() {
        return getTotal() * DISCOUNT_RATE;
    }

    // tax is charged on the amount AFTER the discount. Time: O(n)
    double getTax() {
        return (getTotal() - getDiscount()) * TAX_RATE;
    }

    // final amount the customer pays. Time: O(n)
    double getGrandTotal() {
        return getTotal() - getDiscount() + getTax();
    } 

    // prints the whole bill. Time: O(n)
    void printBill() {
        cout << "\n  ===== BILL =====\n";
        display();                                   // reuse the display function
        cout << fixed << setprecision(2);            // always show 2 decimal places after .
        cout << "  ------------------\n";
        cout << "  Subtotal:    " << getTotal() << "\n";
        cout << "  Discount:   -" << getDiscount() << "\n";
        cout << "  Tax:        +" << getTax() << "\n";
        cout << "  TOTAL:       " << getGrandTotal() << "\n";
    }

    // ---------- undoLast: remove the most recently added item ----------
    // Time: O(n), because in a singly linked list we must walk to find the node BEFORE it
    bool undoLast() { //undotop points to the top of the stack called undonode stack
        if (undoTop == nullptr) return false;      // nothing to undo

        UndoNode* top = undoTop;                   //we create a pointer top; pop: take the top entry off the stack
        undoTop = top->next;
        BillItemNode* target = top->item;          // the order node we must remove
        delete top;                                // free the stack entry

        if (head == target) {                      // target is the first node
            head = target->next;
            if (tail == target) tail = nullptr;    // it was the only node
        } else {
            BillItemNode* prev = head;
            while (prev->next != target) prev = prev->next;   // find the node before target node we want to del
            prev->next = target->next;             // skip over target
            if (tail == target) tail = prev;       // prev is the new last node in case target was tail
        }
        delete target;                             // free the removed item
        return true;        //undo operation was successful
    }

    // ---------- Destructor: runs automatically when the Order is destroyed ----------
    // to avoid memory leak
    
    // Time: O(n).
    ~CustomerOrder() { //undonode and biillitemnode
        BillItemNode* cur = head;      // start at the first node
        while (cur != nullptr) {
            BillItemNode* nxt = cur->next;   // save the next node's address FIRST,
                                          // because after delete we can't read cur->next
            delete cur;                   // free this node's memory
            cur = nxt;                    // move on to the saved next node
        }
        while (undoTop != nullptr) {
        UndoNode* nxt = undoTop->next; 
        delete undoTop;
        undoTop = nxt;
        }
    }
};

// One box of the history list: one finished order.
class HistoryNode {
public:
    int orderId;
    string summary;       // text summary of the items
    double total;         // grand total the customer paid
    HistoryNode* prev;    // the older order (nullptr for the first)
    HistoryNode* next;    // the newer order (nullptr for the last)
    HistoryNode(int id, string s, double t) {
        orderId = id; summary = s; total = t;
        prev = nullptr; next = nullptr;
    }
};

class OrderHistory {
private:
    HistoryNode* head;      // oldest order
    HistoryNode* tail;      // newest order
    HistoryNode* current;   // the order we are looking at now
    int nextId;             // order numbers go 1, 2, 3...

public:
    OrderHistory() { head = nullptr; tail = nullptr; current = nullptr; nextId = 1; }

    OrderHistory(const OrderHistory&) = delete;             // same reason as CustomerOrder
    OrderHistory& operator=(const OrderHistory&) = delete;

    // save a finished order at the end. Time: O(n) for the summary and total, O(1) to link
    void addOrder(CustomerOrder& order) {
        HistoryNode* node = new HistoryNode(nextId++, order.summary(), order.getGrandTotal());
        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;     // old last points forward to the new node
            node->prev = tail;     // new node points backward to the old last
            tail = node;
        }
        current = tail;            // we start by looking at the newest order
    }

    // move to the older order. Time: O(1)
    bool back() {
        if (current == nullptr || current->prev == nullptr) return false;   // already at the first
        current = current->prev;
        return true;
    }

    // move to the newer order. Time: O(1)
    bool forward() {
        if (current == nullptr || current->next == nullptr) return false;   // already at the last
        current = current->next;
        return true;
    }

    // print the order we are looking at. Time: O(1) 
    void showCurrent() {
        if (current == nullptr) { cout << "  (no past orders)\n"; return; }
        cout << "  Order #" << current->orderId << ": " << current->summary
             << " | total " << current->total << "\n";
    }

    // write every order to the file, one line each. Time: O(n)
    bool saveToFile(const string& file) {
        ofstream out(file.c_str());                       // ofstream = writes into a file
        if (!out) { cout << "Could not open " << file << "\n"; return false; }
        HistoryNode* cur = head;
        while (cur != nullptr) {
            out << cur->orderId << "," << cur->total << "," << cur->summary << "\n";
            cur = cur->next;
        }
        return true;
    }

    // read the file back and rebuild the list. Time: O(L), L = number of lines
    bool loadFromFile(const string& file) {
        ifstream in(file.c_str());                        // ifstream = reads from a file
        if (!in) return false;                            // no file yet = no history
        string line;
        while (getline(in, line)) {                       // one line = one order
            stringstream ss(line);
            string id, total, summary;
            if (getline(ss, id, ',') && getline(ss, total, ',') && getline(ss, summary)) { //reads ch until 1st ,
                HistoryNode* node = new HistoryNode(atoi(id.c_str()), summary, atof(total.c_str()));
                if (head == nullptr) {
                    head = tail = node;
                } else {
                    tail->next = node;
                    node->prev = tail;
                    tail = node;
                }
                if (node->orderId >= nextId) nextId = node->orderId + 1;   // keep ids growing, no same ids
            }
        }
        current = tail;                                   // start at the newest order
        return true;
    }

    // free every node. Time: O(n)
    ~OrderHistory() {
        HistoryNode* cur = head;
        while (cur != nullptr) {
            HistoryNode* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }
};

// =====================================================
// addFromMenu: connects my Order to Mariam's menu.
// Returns true if the item was found and added, false otherwise.

// =====================================================
// "Order&" and "MenuManager&" are references: the function works on the REAL objects,
// not copies. That is why the order really gets the new item.
//inline allows f to be used as header file
inline bool addFromMenu(CustomerOrder& order, MenuManager& menu, int itemId, int qty) {
    int i = menu.linearSearchById(itemId);   // searches for the item in mariams array by id
       //food item wasnt found
    if (i == -1 || qty <= 0) return false;   // item doesn't exist or quantity is invalid: stop here

    const MenuItem& m = menu.at(i);          // get the item. "const" = we only read it, never change it
    order.addItem(m.id, m.name, m.price, qty);   // COPY id, name, price into our own node.
                                                 // Later price changes in the menu won't change old orders.
    return true;                             // successssss

    //search menu for id-> then find item at i=position ->check validity -> add item to orde->return true
}

// run a demonstartion of the orders system
void runOrdersDemo();

#endif   // end of the include guard

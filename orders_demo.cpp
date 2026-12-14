// orders_demo.cpp - standalone test program for orders.h (Member: Zarghoon)
#include "orders.h"   // brings in Order, addFromMenu, and (through menu.h) MenuManager

int main() {          // main() is where every C++ program starts running
    MenuManager menu; // an empty menu (Mariam's class)

    // add two items to the menu; each call gives the item the next ID (1, then 2)
    menu.addItem("Zinger Burger", 450, "Food/Fast Food/Burger");
    menu.addItem("Cola", 120, "Drinks/Cold Drinks");

    CustomerOrder order;                      // an empty order (your class)
    addFromMenu(order, menu, 1, 2);   // item ID 1 (Burger), quantity 2
    addFromMenu(order, menu, 2, 1);   // item ID 2 (Cola), quantity 1

    order.display();                  // print every item in the order
    cout << "  Total: " << order.getTotal() << endl;   // expect 1020
        order.printBill();
        order.undoLast();                         // removes the Cola (added last)
    cout << "\n  After undo:\n";
    order.display();                          // should show only the Burger
    return 0;                         // 0 means "the program finished fine"
        history.saveToFile("orders.txt");         // creates orders.txt in the folder

    OrderHistory loaded;
    loaded.loadFromFile("orders.txt");        // rebuild from the file
    cout << "\n  Loaded from file:\n";
    loaded.showCurrent();                     // should show the newest order
    loaded.back();
    loaded.showCurrent();                     // the older order
}

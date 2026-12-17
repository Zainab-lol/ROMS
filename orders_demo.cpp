// orders_demo.cpp - test program for orders.h (Member: Zarghoon)
// In the full program this runs from the Admin menu ("Run orders demo").
// To build it on its own:  g++ -std=c++11 -DORDERS_DEMO_STANDALONE orders_demo.cpp -o orders
#include "orders.h"   // brings in CustomerOrder, addFromMenu, and (through menu.h) MenuManager

void runOrdersDemo() {
    MenuManager menu; // an empty menu (Mariam's class)

    // add two items to the menu; each call gives the item the next ID (1, then 2)
    menu.addItem("Zinger Burger", 450, "Food/Fast Food/Burger");
    menu.addItem("Cola", 120, "Drinks/Cold Drinks");

    CustomerOrder order;              // an empty order (your class)
    addFromMenu(order, menu, 1, 2);   // item ID 1 (Burger), quantity 2
    addFromMenu(order, menu, 2, 1);   // item ID 2 (Cola), quantity 1

    order.display();                  // print every item in the order
    cout << "  Total: " << order.getTotal() << endl;   // expect 1020
    order.printBill();
    order.undoLast();                 // removes the Cola (added last)
    cout << "\n  After undo:\n";
    order.display();                  // should show only the Burger
}

#ifdef ORDERS_DEMO_STANDALONE
int main() {
    runOrdersDemo();
    return 0;
}
#endif is this occreect

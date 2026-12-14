// orders_demo.cpp - standalone test program for orders.h (Member: Zarghoon)
#include "orders.h"

int main() {
    MenuManager menu;
    menu.addItem("Zinger Burger", 450, "Food/Fast Food/Burger");
    menu.addItem("Cola", 120, "Drinks/Cold Drinks");

    CustomerOrder order;
    addFromMenu(order, menu, 1, 2);
    addFromMenu(order, menu, 2, 1);

    order.display();
    cout << "  Total: " << order.getTotal() << endl;
    order.printBill();

    order.undoLast();                         // removes the Cola (added last)
    cout << "\n  After undo:\n";
    order.display();

    OrderHistory history;                     // this line creates "history", it was missing
    history.addOrder(order);                  // order 1 (Burger x2)

    CustomerOrder order2;
    addFromMenu(order2, menu, 2, 3);          // 3 colas
    history.addOrder(order2);                 // order 2

    cout << "\n  History:\n";
    history.showCurrent();                    // order 2 (newest)
    history.back();
    history.showCurrent();                    // order 1
    history.forward();
    history.showCurrent();                    // order 2 again

    history.saveToFile("orders.txt");         // creates orders.txt in the folder

    OrderHistory loaded;
    loaded.loadFromFile("orders.txt");        // rebuild from the file
    cout << "\n  Loaded from file:\n";
    loaded.showCurrent();                     // the newest order
    loaded.back();
    loaded.showCurrent();                     // the older order
    return 0;
}

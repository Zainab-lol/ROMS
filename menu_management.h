#ifndef MENU_MANAGEMENT_H
#define MENU_MANAGEMENT_H

#include <string>
#include <fstream>
using namespace std;
namespace mm {
const int MAX_ITEMS = 100;
const int MAX_CHILDREN = 10;

// ---------- One food item ----------
struct MenuItem {
    int id;
    string name;
    string category;
    double price;
};

// ---------- Node of the category tree ----------
// Example: Menu -> Fast Food -> Burgers
struct CategoryNode {
    string name;
    CategoryNode* children[MAX_CHILDREN];
    int childCount;

    CategoryNode(string n) {
        name = n;
        childCount = 0;
        for (int i = 0; i < MAX_CHILDREN; i++) children[i] = nullptr;
    }
};

// ---------- Menu class (Member 2) ----------
class Menu {
private:
    MenuItem items[MAX_ITEMS];   // ARRAY of menu items
    int count;                   // how many items are stored
    int nextId;                  // id given to the next new item
    CategoryNode* root;          // root of the category TREE

    // helpers for merge sort
    void mergeSortHelper(int left, int right, bool byPrice);
    void mergeParts(int left, int mid, int right, bool byPrice);

    // helpers for the tree (recursive)
    CategoryNode* findCategory(CategoryNode* node, const string& name);
    void printTree(CategoryNode* node, int level);
    void saveTree(ofstream& out, CategoryNode* node);
    void deleteTree(CategoryNode* node);

    bool isSortedById();
    string toLower(string s);

public:
    Menu();
    ~Menu();

    // --- basic management ---
    int  addItem(string name, string category, double price);
    bool editItem(int id, string name, string category, double price);
    bool deleteItem(int id);
    void displayAll();
    int  getCount() { return count; }
    MenuItem* getItemById(int id);          // used by Member 3 (orders)

    // --- searching ---
    int linearSearchById(int id);           // returns index or -1
    int linearSearchByName(string name);    // returns index or -1
    int binarySearchById(int id);           // returns index or -1

    // --- sorting ---
    void bubbleSortByPrice();
    void insertionSortByName();
    void mergeSortByPrice();
    void mergeSortById();

    // --- category tree + recursion ---
    bool addCategory(string parentName, string newName);
    void displayCategoryTree();

    // --- file handling ---
    bool saveToFile(string menuFile, string categoryFile);
    bool loadFromFile(string menuFile, string categoryFile);
};

}// namespace mm
#endif

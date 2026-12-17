#include "menu_management.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;
namespace mm {
// ================= Constructor / Destructor =================
Menu::Menu() {
    count = 0;
    nextId = 1;
    root = new CategoryNode("Menu");
}

Menu::~Menu() {
    deleteTree(root);
}

string Menu::toLower(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + 32;
    }
    return s;
}

// ================= Basic management =================

// Time: O(1) (O(h) if the category is new)
int Menu::addItem(string name, string category, double price) {
    if (count >= MAX_ITEMS) {
        cout << "Menu is full!\n";
        return -1;
    }
    // if category is not in tree, add it under the root
    if (findCategory(root, category) == nullptr) {
        addCategory("Menu", category);
    }
    items[count].id = nextId;
    items[count].name = name;
    items[count].category = category;
    items[count].price = price;
    count++;
    return nextId++;
}

// Time: O(n) because of linear search
bool Menu::editItem(int id, string name, string category, double price) {
    int index = linearSearchById(id);
    if (index == -1) return false;
    if (findCategory(root, category) == nullptr) {
        addCategory("Menu", category);
    }
    items[index].name = name;
    items[index].category = category;
    items[index].price = price;
    return true;
}

// Time: O(n) (search + shifting)
bool Menu::deleteItem(int id) {
    int index = linearSearchById(id);
    if (index == -1) return false;
    for (int i = index; i < count - 1; i++) {
        items[i] = items[i + 1];       // shift left
    }
    count--;
    return true;
}

// Time: O(n)
void Menu::displayAll() {
    if (count == 0) {
        cout << "Menu is empty.\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(25) << "Name"
         << setw(18) << "Category" << "Price\n";
    cout << "--------------------------------------------------------\n";
    for (int i = 0; i < count; i++) {
        cout << left << setw(6) << items[i].id
             << setw(25) << items[i].name
             << setw(18) << items[i].category
             << fixed << setprecision(2) << items[i].price << "\n";
    }
}

// Member 3 can use this to get an item when making an order. Time: O(n)
MenuItem* Menu::getItemById(int id) {
    int index = linearSearchById(id);
    if (index == -1) return nullptr;
    return &items[index];
}

// ================= Searching =================

// Time: O(n)
int Menu::linearSearchById(int id) {
    for (int i = 0; i < count; i++) {
        if (items[i].id == id) return i;
    }
    return -1;
}

// Time: O(n)  (not case sensitive)
int Menu::linearSearchByName(string name) {
    string target = toLower(name);
    for (int i = 0; i < count; i++) {
        if (toLower(items[i].name) == target) return i;
    }
    return -1;
}

bool Menu::isSortedById() {
    for (int i = 0; i < count - 1; i++) {
        if (items[i].id > items[i + 1].id) return false;
    }
    return true;
}

// Time: O(log n) when array is sorted by id
int Menu::binarySearchById(int id) {
    if (!isSortedById()) mergeSortById();   // binary search needs sorted data

    int low = 0, high = count - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (items[mid].id == id) return mid;
        else if (items[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// ================= Sorting =================

// Bubble sort by price. Time: O(n^2)
void Menu::bubbleSortByPrice() {
    for (int i = 0; i < count - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; j++) {
            if (items[j].price > items[j + 1].price) {
                MenuItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;   // already sorted
    }
}

// Insertion sort by name (A to Z). Time: O(n^2)
void Menu::insertionSortByName() {
    for (int i = 1; i < count; i++) {
        MenuItem key = items[i];
        int j = i - 1;
        while (j >= 0 && toLower(items[j].name) > toLower(key.name)) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = key;
    }
}

// Merge sort (uses RECURSION). Time: O(n log n)
void Menu::mergeSortByPrice() { mergeSortHelper(0, count - 1, true); }
void Menu::mergeSortById()    { mergeSortHelper(0, count - 1, false); }

void Menu::mergeSortHelper(int left, int right, bool byPrice) {
    if (left >= right) return;                  // base case
    int mid = (left + right) / 2;
    mergeSortHelper(left, mid, byPrice);        // sort left half
    mergeSortHelper(mid + 1, right, byPrice);   // sort right half
    mergeParts(left, mid, right, byPrice);      // join them
}

void Menu::mergeParts(int left, int mid, int right, bool byPrice) {
    MenuItem temp[MAX_ITEMS];
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        bool takeLeft;
        if (byPrice) takeLeft = items[i].price <= items[j].price;
        else         takeLeft = items[i].id <= items[j].id;

        if (takeLeft) temp[k++] = items[i++];
        else          temp[k++] = items[j++];
    }
    while (i <= mid)   temp[k++] = items[i++];
    while (j <= right) temp[k++] = items[j++];

    for (int x = 0; x < k; x++) {
        items[left + x] = temp[x];
    }
}

// ================= Category tree (recursion) =================

// Recursive search in the tree. Time: O(number of categories)
CategoryNode* Menu::findCategory(CategoryNode* node, const string& name) {
    if (node == nullptr) return nullptr;
    if (toLower(node->name) == toLower(name)) return node;   // found

    for (int i = 0; i < node->childCount; i++) {
        CategoryNode* result = findCategory(node->children[i], name);
        if (result != nullptr) return result;
    }
    return nullptr;
}

bool Menu::addCategory(string parentName, string newName) {
    CategoryNode* parent = findCategory(root, parentName);
    if (parent == nullptr) return false;                     // parent not found
    if (findCategory(root, newName) != nullptr) return false; // already exists
    if (parent->childCount >= MAX_CHILDREN) return false;

    parent->children[parent->childCount++] = new CategoryNode(newName);
    return true;
}

// Recursive print (preorder). Time: O(categories * items)
void Menu::printTree(CategoryNode* node, int level) {
    if (node == nullptr) return;

    for (int i = 0; i < level; i++) cout << "    ";
    cout << "+ " << node->name << "\n";

    // print items that belong to this category
    for (int i = 0; i < count; i++) {
        if (toLower(items[i].category) == toLower(node->name)) {
            for (int s = 0; s < level + 1; s++) cout << "    ";
            cout << "- [" << items[i].id << "] " << items[i].name
                 << "  Rs." << items[i].price << "\n";
        }
    }
    // go to the children
    for (int i = 0; i < node->childCount; i++) {
        printTree(node->children[i], level + 1);
    }
}

void Menu::displayCategoryTree() {
    printTree(root, 0);
}

void Menu::deleteTree(CategoryNode* node) {
    if (node == nullptr) return;
    for (int i = 0; i < node->childCount; i++) {
        deleteTree(node->children[i]);
    }
    delete node;
}

// ================= File handling =================

// writes lines like:  parent|child
void Menu::saveTree(ofstream& out, CategoryNode* node) {
    for (int i = 0; i < node->childCount; i++) {
        out << node->name << "|" << node->children[i]->name << "\n";
        saveTree(out, node->children[i]);
    }
}

bool Menu::saveToFile(string menuFile, string categoryFile) {
    ofstream out(menuFile.c_str());
    if (!out) return false;
    for (int i = 0; i < count; i++) {
        out << items[i].id << "|" << items[i].name << "|"
            << items[i].category << "|" << items[i].price << "\n";
    }
    out.close();

    ofstream catOut(categoryFile.c_str());
    if (!catOut) return false;
    saveTree(catOut, root);
    catOut.close();
    return true;
}

bool Menu::loadFromFile(string menuFile, string categoryFile) {
    // 1) load categories first
    ifstream catIn(categoryFile.c_str());
    if (catIn) {
        string line;
        while (getline(catIn, line)) {
            stringstream ss(line);
            string parent, child;
            getline(ss, parent, '|');
            getline(ss, child, '|');
            if (!parent.empty() && !child.empty()) addCategory(parent, child);
        }
        catIn.close();
    }

    // 2) load menu items
    ifstream in(menuFile.c_str());
    if (!in) return false;

    count = 0;
    nextId = 1;
    string line;
    while (getline(in, line) && count < MAX_ITEMS) {
        stringstream ss(line);
        string idStr, name, category, priceStr;
        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, category, '|');
        getline(ss, priceStr, '|');
        if (idStr.empty()) continue;

        items[count].id = stoi(idStr);
        items[count].name = name;
        items[count].category = category;
        items[count].price = stod(priceStr);
        if (items[count].id >= nextId) nextId = items[count].id + 1;
        if (findCategory(root, category) == nullptr) addCategory("Menu", category);
        count++;
    }
    in.close();
    return true;
}
} // namespace mm

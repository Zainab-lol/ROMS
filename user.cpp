#include "user.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
using namespace std;

User::User(int id, string username, string password) {
    this->id = id;
    this->username = username;
    this->password = password;
}

// ================= UserManager =================

UserManager::UserManager() {
    count = 0;
    nextId = 1;
}

UserManager::~UserManager() {
    for (int i = 0; i < count; i++) delete users[i];
}

// Makes the correct child object for the role.
User* UserManager::createUser(int id, string username, string password, int role) {
    if (role == ROLE_ADMIN)    return new Admin(id, username, password);
    if (role == ROLE_CUSTOMER) return new Customer(id, username, password);
    if (role == ROLE_CASHIER)  return new Cashier(id, username, password);
    if (role == ROLE_KITCHEN)  return new KitchenStaff(id, username, password);
    return nullptr;
}

// Linear search. Time: O(n)
int UserManager::linearSearchByUsername(string username) {
    for (int i = 0; i < count; i++) {
        if (users[i]->getUsername() == username) return i;
    }
    return -1;
}

// Time: O(n) because of the duplicate check
bool UserManager::addUser(string username, string password, int role) {
    if (count >= MAX_USERS) return false;
    if (username.empty() || password.empty()) return false;
    if (username.find('|') != string::npos) return false;   // '|' is used in file
    if (password.find('|') != string::npos) return false;
    if (linearSearchByUsername(username) != -1) return false; // already exists

    User* u = createUser(nextId, username, password, role);
    if (u == nullptr) return false;

    users[count++] = u;
    nextId++;
    return true;
}

// Time: O(n)
User* UserManager::login(string username, string password) {
    int index = linearSearchByUsername(username);
    if (index == -1) return nullptr;
    if (!users[index]->checkPassword(password)) return nullptr;
    return users[index];
}

// Time: O(n) (search + shifting)
int UserManager::deleteUser(string username, string currentUsername) {
    int index = linearSearchByUsername(username);
    if (index == -1) return 1;
    if (username == currentUsername) return 2;

    delete users[index];
    for (int i = index; i < count - 1; i++) {
        users[i] = users[i + 1];     // shift left
    }
    count--;
    return 0;
}

// Time: O(n)
void UserManager::displayAll() {
    cout << left << setw(6) << "ID" << setw(20) << "Username" << "Role\n";
    cout << "------------------------------------------\n";
    for (int i = 0; i < count; i++) {
        cout << left << setw(6) << users[i]->getId()
             << setw(20) << users[i]->getUsername()
             << users[i]->getRoleName() << "\n";
    }
}

// ================= File handling =================
// Line format:  id|username|password|role

bool UserManager::saveToFile(string fileName) {
    ofstream out(fileName.c_str());
    if (!out) return false;
    for (int i = 0; i < count; i++) {
        out << users[i]->getId() << "|" << users[i]->getUsername() << "|"
            << users[i]->getPassword() << "|" << users[i]->getRoleCode() << "\n";
    }
    out.close();
    return true;
}

bool UserManager::loadFromFile(string fileName) {
    ifstream in(fileName.c_str());
    if (!in) return false;

    string line;
    while (getline(in, line) && count < MAX_USERS) {
        stringstream ss(line);
        string idStr, username, password, roleStr;
        getline(ss, idStr, '|');
        getline(ss, username, '|');
        getline(ss, password, '|');
        getline(ss, roleStr, '|');
        if (idStr.empty() || roleStr.empty()) continue;

        int id = stoi(idStr);
        User* u = createUser(id, username, password, stoi(roleStr));
        if (u == nullptr) continue;

        users[count++] = u;
        if (id >= nextId) nextId = id + 1;
    }
    in.close();
    return true;
}
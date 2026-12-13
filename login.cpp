#include "Login.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
using namespace std;

// ================= Input helpers =================

string readLine(string prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {          // input closed (Ctrl+D / Ctrl+Z)
        cout << "\nInput ended. Exiting.\n";
        exit(0);
    }
    return s;
}

int readInt(string prompt) {
    while (true) {
        string s = readLine(prompt);
        stringstream ss(s);
        int x;
        char extra;
        if (ss >> x && !(ss >> extra)) return x;
        cout << "Please enter a number.\n";
    }
}

double readDouble(string prompt) {
    while (true) {
        string s = readLine(prompt);
        stringstream ss(s);
        double x;
        char extra;
        if (ss >> x && !(ss >> extra)) return x;
        cout << "Please enter a valid price.\n";
    }
}

// ================= Login class =================

Login::Login(UserManager& userManager) : users(userManager) {
    currentUser = nullptr;
}

// Rule: at least 3 characters, no spaces, no '|'. Time: O(length)
bool Login::isValidUsername(const string& name) {
    if (name.length() < 3) return false;
    for (int i = 0; i < (int)name.length(); i++) {
        if (name[i] == ' ' || name[i] == '|') return false;
    }
    return true;
}

// Rule: at least 4 characters, no '|'. Time: O(length)
bool Login::isValidPassword(const string& pass) {
    if (pass.length() < 4) return false;
    for (int i = 0; i < (int)pass.length(); i++) {
        if (pass[i] == '|') return false;
    }
    return true;
}

// Time: O(n) per try (linear search inside UserManager)
User* Login::attemptLogin() {
    for (int attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; attempt++) {
        string name = readLine("Username (leave empty to cancel): ");
        if (name.empty()) {
            cout << "Login cancelled.\n";
            return nullptr;
        }
        string pass = readLine("Password: ");

        User* u = users.login(name, pass);
        if (u != nullptr) {
            currentUser = u;
            cout << "Welcome, " << u->getUsername()
                 << " (" << u->getRoleName() << ")\n";
            return u;
        }
        cout << "Wrong username or password. Tries left: "
             << (MAX_LOGIN_ATTEMPTS - attempt) << "\n";
    }
    cout << "Too many wrong tries. Going back to the start screen.\n";
    return nullptr;
}

// Time: O(n) (duplicate check inside addUser)
bool Login::registerCustomer() {
    string name = readLine("Choose username (min 3 letters, no spaces): ");
    if (!isValidUsername(name)) {
        cout << "Invalid username. Use at least 3 characters, no spaces or '|'.\n";
        return false;
    }
    string pass = readLine("Choose password (min 4 characters): ");
    if (!isValidPassword(pass)) {
        cout << "Invalid password. Use at least 4 characters and no '|'.\n";
        return false;
    }
    string again = readLine("Type password again: ");
    if (again != pass) {
        cout << "Passwords do not match.\n";
        return false;
    }
    if (!users.addUser(name, pass, ROLE_CUSTOMER)) {
        cout << "This username is already taken.\n";
        return false;
    }
    cout << "Registered! You can login now.\n";
    return true;
}

void Login::logout() {
    currentUser = nullptr;
    cout << "Logged out.\n";
}
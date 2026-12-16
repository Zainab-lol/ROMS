#ifndef LOGIN_H
#define LOGIN_H

#include <string>
#include "user.h"
using namespace std;

// ---------- small input helpers (used by main.cpp too) ----------
// They read a whole line, so cin never gets stuck on wrong input.
string readLine(string prompt);
int    readInt(string prompt);
double readDouble(string prompt);

const int MAX_LOGIN_ATTEMPTS = 3;

// ---------- Login class (Member 1) ----------
// Handles login, registration and logout. It keeps track of who is logged in.
class Login {
private:
    UserManager& users;      // the list of all users (shared with main.cpp)
    User* currentUser;       // nullptr when nobody is logged in

    bool isValidUsername(const string& name);
    bool isValidPassword(const string& pass);

public:
    Login(UserManager& userManager);

    // Asks username and password. Gives up to 3 tries.
    // Returns the user if correct, or nullptr if cancelled / failed.
    User* attemptLogin();

    // Registers a new Customer after checking the rules.
    // Returns true if the user was added (main.cpp then saves the file).
    bool registerCustomer();

    void  logout();
    bool  isLoggedIn()      { return currentUser != nullptr; }
    User* getCurrentUser()  { return currentUser; }
};

#endif
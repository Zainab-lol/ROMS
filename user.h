#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

const int MAX_USERS = 100;

enum Role {
    ROLE_ADMIN    = 1,
    ROLE_CUSTOMER = 2,
    ROLE_CASHIER  = 3,
    ROLE_KITCHEN  = 4
};

// ---------- Base class ----------
class User {
protected:
    int id;
    string username;
    string password;

public:
    User(int id, string username, string password);
    virtual ~User() {}

    int    getId() const       { return id; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    bool   checkPassword(string p) const { return password == p; }

    virtual int    getRoleCode() const = 0;   // each child gives its own role
    virtual string getRoleName() const = 0;
};

// ---------- Child classes ----------
class Admin : public User {
public:
    Admin(int id, string u, string p) : User(id, u, p) {}
    int    getRoleCode() const { return ROLE_ADMIN; }
    string getRoleName() const { return "Admin"; }
};

class Customer : public User {
public:
    Customer(int id, string u, string p) : User(id, u, p) {}
    int    getRoleCode() const { return ROLE_CUSTOMER; }
    string getRoleName() const { return "Customer"; }
};

class Cashier : public User {
public:
    Cashier(int id, string u, string p) : User(id, u, p) {}
    int    getRoleCode() const { return ROLE_CASHIER; }
    string getRoleName() const { return "Cashier"; }
};

class KitchenStaff : public User {
public:
    KitchenStaff(int id, string u, string p) : User(id, u, p) {}
    int    getRoleCode() const { return ROLE_KITCHEN; }
    string getRoleName() const { return "Kitchen Staff"; }
};

// ---------- Manages all users (ARRAY of pointers) ----------
class UserManager {
private:
    User* users[MAX_USERS];
    int count;
    int nextId;

    User* createUser(int id, string username, string password, int role);

public:
    UserManager();
    ~UserManager();

    int   getCount() { return count; }
    bool  addUser(string username, string password, int role);
    int   linearSearchByUsername(string username);   // index or -1
    User* login(string username, string password);   // nullptr if wrong

    // returns 0 = deleted, 1 = not found, 2 = cannot delete yourself
    int   deleteUser(string username, string currentUsername);

    void  displayAll();
    bool  saveToFile(string fileName);
    bool  loadFromFile(string fileName);
};

#endif
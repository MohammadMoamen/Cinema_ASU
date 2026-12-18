// auth.cpp - login and sign-up (owner: M2)
#define _CRT_SECURE_NO_WARNINGS   // lets Visual Studio accept strcpy
#include <iostream>
#include <cstring>
#include "auth.h"
#include "data.h"
#include "utils.h"
using namespace std;

// Asks for admin name and password and checks them against users[].
// Returns: true if an admin account matched.
bool adminLogin() {
    cout << "TODO: adminLogin (M2)\n";
    return true;   // stub: lets everyone in so the menus can be tested
}

// Asks for a customer name and password. On success copies the name into name[].
// Parameters: name - receives the logged-in customer's name.
// Returns: true if the login succeeded.
bool customerLogin(char name[]) {
    cout << "TODO: customerLogin (M2)\n";
    strcpy(name, "ali");   // stub: pretend the sample customer logged in
    return true;
}

// Creates a new customer account. On success copies the new name into name[].
// Parameters: name - receives the new customer's name.
// Returns: true if the account was created.
bool customerSignUp(char name[]) {
    cout << "TODO: customerSignUp (M2)\n";
    name[0] = '\0';
    return false;
}

// Searches users[] for a user with this exact name.
// Parameters: name - the name to look for.
// Returns: the index in users[], or -1 if not found.
int findUserByName(const char name[]) {
    cout << "TODO: findUserByName (M2)\n";
    (void)name;   // unused until implemented
    return -1;
}

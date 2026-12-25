// auth.cpp - log in and sign up (owner: M2)
//
// CHANGES (by M1 while joining, each edited line is marked with CHANGED):
//   - removed main(), the start menu, the structs, the sample data, nextUserId(),
//     readInt() and readString(): they are shared now, in data.cpp, utils.cpp and main.cpp
//   - added saveAll() after a sign up: the files must match the arrays
//   - moved runAdminLogin() and runCustomerEntry() to main.cpp: all the flows are there
#include <iostream>
#include <cstring>
#include "auth.h"
#include "data.h"
#include "utils.h"
#include "fileio.h"
using namespace std;

// Searches the users array for a name (linear search).
// Parameters: name - the name to look for
// Returns: the index of the user in the array, or -1 if not found
int findUserByName(const char name[])
{
    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].name, name) == 0)   // 0 means the strings are equal
            return i;
    }
    return -1;
}

// Checks that a user exists, has the right role and typed the right password.
// Parameters: name, password - what the user typed
//             role - ADMIN or CUSTOMER
// Returns: true if all three match, false otherwise
bool checkLogin(const char name[], const char password[], Role role)
{
    int index = findUserByName(name);

    if (index == -1)                  // must be checked before using users[index]
        return false;
    if (users[index].role != role)    // a customer cannot log in as an admin
        return false;

    return strcmp(users[index].password, password) == 0;
}

// Asks for an admin name and password. This is ONE try only;
// runAdminLogin() counts the 3 tries.
// Parameters: none
// Returns: true if the log in is correct, false otherwise
bool adminLogin()
{
    char name[NAME_SIZE];
    char password[PASSWORD_SIZE];

    // read both before checking, so a wrong try does not say which one was wrong
    readString("Admin name: ", name, NAME_SIZE);
    readString("Password: ", password, PASSWORD_SIZE);

    return checkLogin(name, password, ADMIN);
}

// Asks for a customer name and password (one try).
// Parameters: name - filled with the typed name. Arrays are passed by
//             reference, so the caller sees it. Its size must be NAME_SIZE.
// Returns: true if the log in is correct, false otherwise
bool customerLogin(char name[])
{
    char password[PASSWORD_SIZE];

    readString("Name: ", name, NAME_SIZE);
    readString("Password: ", password, PASSWORD_SIZE);

    return checkLogin(name, password, CUSTOMER);
}

// Creates a new customer and adds it to the end of the users array.
// Refuses when the array is full, the name is empty or already taken,
// or the password is empty.
// Parameters: none
// Returns: true if the account was created, false otherwise
bool customerSignUp()
{
    // 1) stop if there is no empty place in the array
    if (userCount >= MAX_USERS)
    {
        cout << "Sorry, no more accounts can be created.\n";
        return false;
    }

    // 2) fill a new user, and leave at the first problem. The array is not touched yet
    User newUser;

    readString("Choose a name: ", newUser.name, NAME_SIZE);
    if (strlen(newUser.name) == 0 || newUser.name[0] == ' ')
    {
        cout << "The name cannot be empty or start with a space.\n";
        return false;
    }
    // names must be different, because log in and bookings use the name
    if (findUserByName(newUser.name) != -1)
    {
        cout << "This name is already taken.\n";
        return false;
    }

    readString("Choose a password: ", newUser.password, PASSWORD_SIZE);
    if (strlen(newUser.password) == 0)
    {
        cout << "The password cannot be empty.\n";
        return false;
    }

    // 3) everything is correct, so give the user an id. Sign up can never make an admin
    newUser.id = nextUserId();
    newUser.role = CUSTOMER;

    users[userCount] = newUser;   // the first free slot is at userCount
    userCount++;
    saveAll();   // CHANGED: added, keeps the files up to date
    return true;
}

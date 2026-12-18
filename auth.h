// auth.h - login and sign-up (owner: M2)
#ifndef AUTH_H
#define AUTH_H

// Asks for admin name and password and checks them against users[].
// Returns: true if an admin account matched.
bool adminLogin();

// Asks for a customer name and password. On success copies the name into name[].
// Parameters: name - receives the logged-in customer's name.
// Returns: true if the login succeeded.
bool customerLogin(char name[]);

// Creates a new customer account. On success copies the new name into name[].
// Parameters: name - receives the new customer's name.
// Returns: true if the account was created.
bool customerSignUp(char name[]);

// Searches users[] for a user with this exact name.
// Parameters: name - the name to look for.
// Returns: the index in users[], or -1 if not found.
int findUserByName(const char name[]);

#endif // AUTH_H

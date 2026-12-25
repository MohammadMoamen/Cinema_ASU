// auth.h - log in and sign up (owner: M2)
//
// CHANGES (by M1 while joining):
//   - customerSignUp() has no parameter now: this is how M2 wrote it
//   - added checkLogin(): M2 uses it in both log ins
#ifndef AUTH_H
#define AUTH_H

#include "data.h"

// Each function is explained in auth.cpp
int findUserByName(const char name[]);
bool checkLogin(const char name[], const char password[], Role role);
bool adminLogin();
bool customerLogin(char name[]);
bool customerSignUp();

#endif

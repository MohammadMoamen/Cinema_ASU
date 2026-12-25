// utils.h - input and screen helpers (owner: M1)
//
// CHANGES AFTER JOINING THE TEAM'S PARTS:
//   - added readInt with a prompt: M3 and M4 call it this way
//   - added readString with a prompt: M2 and M5 call it this way
#ifndef UTILS_H
#define UTILS_H

// Each function is explained in utils.cpp
// Two functions can have the same name if their parameters are different (overloading)
int readInt(int min, int max);
int readInt(const char prompt[], int min, int max);
double readDouble(double min, double max);
void readString(char text[], int size);
void readString(const char prompt[], char text[], int size);
bool readYesNo();
void pause();
void printHeader(const char title[]);

#endif

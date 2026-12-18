// utils.h - safe input helpers and screen helpers (owner: M1)
#ifndef UTILS_H
#define UTILS_H

// Reads a whole number between min and max (inclusive).
// Re-prompts on letters or out-of-range values. Always clears the rest
// of the line, so getline / readString works right after it.
// Returns: the valid number.
int readInt(int min, int max);

// Reads a decimal number between min and max (inclusive). Same rules as readInt.
// Returns: the valid number.
double readDouble(double min, double max);

// Reads one line of text into buf (at most size - 1 characters).
// Re-prompts if the line is empty. Returns: nothing.
void readString(char buf[], int size);

// Reads y/Y or n/N. Re-prompts on anything else.
// Returns: true for yes, false for no.
bool readYesNo();

// Waits until the user presses Enter. Returns: nothing.
void pause();

// Prints a title between two lines of '=' signs. Returns: nothing.
void printHeader(const char title[]);

#endif // UTILS_H

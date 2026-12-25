// utils.cpp - input and screen helpers (owner: M1)
#include <iostream>
#include <limits>
#include <cstdlib>
#include "utils.h"
using namespace std;

// Reads a whole number, and asks again for letters or a number out of range
// Parameters: min, max - the allowed range
// Returns: the correct number
int readInt(int min, int max) {
    // x is changed only by cin, and the loop runs until the number is correct
    int x;
    while (true) {
        // cin fails if the user types letters. peek() looks at the next character without taking it,
        // so 3x is refused too
        cin >> x;
        if (cin.eof()) exit(0);                                // the input was closed
        bool bad = cin.fail() || cin.peek() != '\n';           // letters, or something like 3x
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');   // clear the line so getline works after
        if (!bad && x >= min && x <= max) return x;
        cout << "Enter a number from " << min << " to " << max << ": ";
    }
}

// Same as readInt, but prints a message first
// Parameters: prompt - the message, min, max - the allowed range
// Returns: the correct number
int readInt(const char prompt[], int min, int max) {
    // print the message, then let the first readInt do the work
    cout << prompt;
    return readInt(min, max);
}

// Reads a decimal number, and asks again for letters or a number out of range
// Parameters: min, max - the allowed range
// Returns: the correct number
double readDouble(double min, double max) {
    // the same steps as readInt, but for a number like 85.5
    double x;
    while (true) {
        cin >> x;
        if (cin.eof()) exit(0);
        bool bad = cin.fail() || cin.peek() != '\n';
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (!bad && x >= min && x <= max) return x;
        cout << "Enter a number from " << min << " to " << max << ": ";
    }
}

// Reads one line of text, and asks again if it is empty or too long
// Parameters: text - filled with the line, size - the size of the text array
// Returns: nothing
void readString(char text[], int size) {
    while (true) {
        // getline reads spaces too, but cin >> text would stop at the first space
        cin.getline(text, size);
        if (cin.eof()) exit(0);
        if (cin.fail()) {                                      // the line was longer than the array
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Too long (max " << size - 1 << " letters). Try again: ";
        }
        else if (text[0] == '\0') cout << "It cannot be empty. Try again: ";
        else return;
    }
}

// Same as readString, but prints a message first
// Parameters: prompt - the message, text - filled with the line, size - the size of the text array
// Returns: nothing
void readString(const char prompt[], char text[], int size) {
    cout << prompt;
    readString(text, size);
}

// Reads y or n, and asks again for anything else
// Parameters: none
// Returns: true for y, false for n
bool readYesNo() {
    // read a full line, then accept it only if it is exactly one letter
    char t[10];
    while (true) {
        readString(t, 10);
        if ((t[0] == 'y' || t[0] == 'Y') && t[1] == '\0') return true;
        if ((t[0] == 'n' || t[0] == 'N') && t[1] == '\0') return false;
        cout << "Please type y or n: ";
    }
}

// Waits until the user presses Enter
// Parameters: none
// Returns: nothing
void pause() {
    cout << "Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Prints a title between two lines
// Parameters: title - the text to print
// Returns: nothing
void printHeader(const char title[]) {
    cout << "\n========================================" << endl;
    cout << "  " << title << endl;
    cout << "========================================" << endl;
}

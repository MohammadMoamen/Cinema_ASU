// utils.cpp - safe input helpers and screen helpers (owner: M1)
#define _CRT_SECURE_NO_WARNINGS   // lets Visual Studio accept strcpy
#include <iostream>
#include <limits>
#include <cstring>
#include "utils.h"
using namespace std;

// Throws away everything left on the current input line (up to and including Enter).
// Parameters: none. Returns: nothing.
static void clearLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads a whole number between min and max (inclusive).
// Rejects letters (e.g. "abc"), extra text (e.g. "3x") and out-of-range values.
// Parameters: min, max - the allowed range.
// Returns: the valid number (or min if input has ended).
int readInt(int min, int max) {
    int value;
    while (true) {
        cin >> value;
        if (cin.eof()) {
            return min;   // no more input (e.g. window closed): pick a safe value
        }
        if (cin.fail() || cin.peek() != '\n') {
            cin.clear();
            clearLine();
            cout << "Invalid input. Please enter a number: ";
            continue;
        }
        clearLine();   // remove the Enter so getline works afterwards
        if (value < min || value > max) {
            cout << "Please enter a number between " << min << " and " << max << ": ";
            continue;
        }
        return value;
    }
}

// Reads a decimal number between min and max (inclusive). Same rules as readInt.
// Parameters: min, max - the allowed range.
// Returns: the valid number (or min if input has ended).
double readDouble(double min, double max) {
    double value;
    while (true) {
        cin >> value;
        if (cin.eof()) {
            return min;
        }
        if (cin.fail() || cin.peek() != '\n') {
            cin.clear();
            clearLine();
            cout << "Invalid input. Please enter a number: ";
            continue;
        }
        clearLine();
        if (value < min || value > max) {
            cout << "Please enter a number between " << min << " and " << max << ": ";
            continue;
        }
        return value;
    }
}

// Reads one line of text into buf. Text longer than size - 1 is cut off.
// Re-prompts if the line is empty.
// Parameters: buf - where the text is stored; size - length of buf.
// Returns: nothing.
void readString(char buf[], int size) {
    while (true) {
        cin.getline(buf, size);
        if (cin.eof() && buf[0] == '\0') {
            return;   // no more input
        }
        if (cin.fail()) {
            // line was longer than the buffer: keep what fits, drop the rest
            cin.clear();
            clearLine();
        }
        if (buf[0] == '\0') {
            cout << "Input cannot be empty. Try again: ";
            continue;
        }
        return;
    }
}

// Reads y/Y or n/N. Re-prompts on anything else.
// Parameters: none. Returns: true for yes, false for no.
bool readYesNo() {
    char answer[10];
    while (true) {
        readString(answer, 10);
        if (cin.eof()) {
            return false;
        }
        if (strcmp(answer, "y") == 0 || strcmp(answer, "Y") == 0) {
            return true;
        }
        if (strcmp(answer, "n") == 0 || strcmp(answer, "N") == 0) {
            return false;
        }
        cout << "Please type y or n: ";
    }
}

// Waits until the user presses Enter.
// Parameters: none. Returns: nothing.
void pause() {
    cout << "\nPress Enter to continue...";
    clearLine();
}

// Prints a title between two lines of '=' signs.
// Parameters: title - the text to show. Returns: nothing.
void printHeader(const char title[]) {
    cout << "\n========================================\n";
    cout << "  " << title << "\n";
    cout << "========================================\n";
}

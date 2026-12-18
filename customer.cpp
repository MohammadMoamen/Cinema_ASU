// customer.cpp - browsing movies and shows (owner: M5)
#include <iostream>
#include "customer.h"
#include "data.h"
#include "utils.h"
using namespace std;

// Prints every movie with its shows and free seats.
// Returns: nothing.
void viewMoviesAndShows() {
    cout << "TODO: viewMoviesAndShows (M5)\n";
}

// Asks for a word and prints movies whose title contains it (case-insensitive).
// Returns: nothing.
void searchMovie() {
    cout << "TODO: searchMovie (M5)\n";
}

// Copies src into dst with all letters changed to lowercase.
// Parameters: src - original text; dst - receives the lowercase copy (same size as src).
// Returns: nothing.
void toLowerCopy(const char src[], char dst[]) {
    cout << "TODO: toLowerCopy (M5)\n";
    (void)src;     // unused until implemented
    dst[0] = '\0';
}

// Counts free ('O') seats in one show.
// Parameters: showIndex - position in shows[].
// Returns: the number of free seats.
int countFreeSeats(int showIndex) {
    cout << "TODO: countFreeSeats (M5)\n";
    (void)showIndex;   // unused until implemented
    return 0;
}

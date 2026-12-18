// customer.h - browsing movies and shows (owner: M5)
#ifndef CUSTOMER_H
#define CUSTOMER_H

// Prints every movie with its shows and free seats.
// Returns: nothing.
void viewMoviesAndShows();

// Asks for a word and prints movies whose title contains it (case-insensitive).
// Returns: nothing.
void searchMovie();

// Copies src into dst with all letters changed to lowercase.
// Parameters: src - original text; dst - receives the lowercase copy (same size as src).
// Returns: nothing.
void toLowerCopy(const char src[], char dst[]);

// Counts free ('O') seats in one show.
// Parameters: showIndex - position in shows[].
// Returns: the number of free seats.
int countFreeSeats(int showIndex);

#endif // CUSTOMER_H

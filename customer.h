// customer.h - browse and search the movies (owner: M5)
//
// CHANGES (by M1 while joining):
//   - toLowerCopy() is now toLower(), and countFreeSeats() takes a Show: this is how M5 wrote them
//   - added printMovieWithShows(): M5 uses it in browse and search
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "data.h"

// Each function is explained in customer.cpp
void toLower(char str[]);
int countFreeSeats(Show show);
void printMovieWithShows(int movieIndex);
void viewMoviesAndShows();
void searchMovie();

#endif

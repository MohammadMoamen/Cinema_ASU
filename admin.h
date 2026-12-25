// admin.h - add movies and shows (owner: M3)
//
// CHANGES (by M1 while joining):
//   - hallTimeClash() also takes the duration: this is how M3 wrote it
//   - added readPrice(), printTime() and printSeatMap(): M3's own helpers
#ifndef ADMIN_H
#define ADMIN_H

#include <string>

// Each function is explained in admin.cpp
double readPrice(std::string prompt);
void printTime(int hour, int minute);
int findMovieById(int id);
bool hallTimeClash(int hall, int hour, int minute, int duration);
void addMovie();
void addShow();
void printSeatMap();

#endif

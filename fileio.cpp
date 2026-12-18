// fileio.cpp - BONUS: saving and loading data to text files
// Each function is owned by the member named in its comment.
// All functions are stubs for now. While loadAll() returns false,
// preloadData() uses the built-in sample data.
#include <iostream>
#include "fileio.h"
#include "data.h"
using namespace std;

// ===================== M2: users =====================

// Writes users[] to users.txt. Returns: nothing.
void saveUsers() {
    cout << "TODO: saveUsers (M2)\n";
}

// Reads users.txt into users[]. Returns: true if the file was read.
bool loadUsers() {
    return false;   // TODO: loadUsers (M2)
}

// ===================== M3: movies and shows =====================

// Writes movies[] to movies.txt. Returns: nothing.
void saveMovies() {
    cout << "TODO: saveMovies (M3)\n";
}

// Reads movies.txt into movies[]. Returns: true if the file was read.
bool loadMovies() {
    return false;   // TODO: loadMovies (M3)
}

// Writes shows[] (including seat maps) to shows.txt. Returns: nothing.
void saveShows() {
    cout << "TODO: saveShows (M3)\n";
}

// Reads shows.txt into shows[]. Returns: true if the file was read.
bool loadShows() {
    return false;   // TODO: loadShows (M3)
}

// ===================== M5: bookings =====================

// Writes bookings[] to bookings.txt. Returns: nothing.
void saveBookings() {
    cout << "TODO: saveBookings (M5)\n";
}

// Reads bookings.txt into bookings[]. Returns: true if the file was read.
bool loadBookings() {
    return false;   // TODO: loadBookings (M5)
}

// ===================== M1: everything at once =====================

// Loads every file. Returns: true only if all files were read.
// (Stub: returns false so the sample data is used. Silent on purpose,
//  because it runs at every start-up.)
bool loadAll() {
    return false;   // TODO: loadAll (M1) - call the four load functions
}

// Saves every file. Returns: nothing.
void saveAll() {
    cout << "TODO: saveAll (M1)\n";
}

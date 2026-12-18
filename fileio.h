// fileio.h - BONUS: saving and loading data to text files
// Owners: users (M2), movies + shows (M3), bookings (M5), loadAll/saveAll (M1).
// File I/O must NOT be used in main.cpp - call these from your own module.
#ifndef FILEIO_H
#define FILEIO_H

// ---------- M2 ----------
// Writes users[] to users.txt. Returns: nothing.
void saveUsers();
// Reads users.txt into users[]. Returns: true if the file was read.
bool loadUsers();

// ---------- M3 ----------
// Writes movies[] to movies.txt. Returns: nothing.
void saveMovies();
// Reads movies.txt into movies[]. Returns: true if the file was read.
bool loadMovies();
// Writes shows[] (including seat maps) to shows.txt. Returns: nothing.
void saveShows();
// Reads shows.txt into shows[]. Returns: true if the file was read.
bool loadShows();

// ---------- M5 ----------
// Writes bookings[] to bookings.txt. Returns: nothing.
void saveBookings();
// Reads bookings.txt into bookings[]. Returns: true if the file was read.
bool loadBookings();

// ---------- M1 ----------
// Loads every file. Returns: true only if all files were read.
bool loadAll();
// Saves every file. Returns: nothing.
void saveAll();

#endif // FILEIO_H

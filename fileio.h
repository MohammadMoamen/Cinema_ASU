// fileio.h - BONUS: save and load the data
// Do not use file I/O in main.cpp.
//
// CHANGES (by M1 while joining):
//   - saveMovies / saveShows / loadMovies / loadShows are now two functions,
//     saveMoviesAndShows() and loadMoviesAndShows(): this is how M3 wrote them
//   - users and bookings are written by M1: M6's part did not have them
#ifndef FILEIO_H
#define FILEIO_H

// Each function is explained in fileio.cpp. The load functions return false if something is wrong
void saveMoviesAndShows();     // M3
bool loadMoviesAndShows();     // M3

void saveUsers();              // M1
bool loadUsers();              // M1
void saveBookings();           // M1
bool loadBookings();           // M1
bool dataFits();               // M1
void saveAll();                // M1
bool loadAll();                // M1

#endif

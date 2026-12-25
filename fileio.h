// fileio.h - BONUS: save and load the data (not used yet)
// Do not use file I/O in main.cpp.
//
// CHANGES (by M1 while joining):
//   - saveMovies / saveShows / loadMovies / loadShows are now two functions,
//     saveMoviesAndShows() and loadMoviesAndShows(): this is how M3 wrote them
#ifndef FILEIO_H
#define FILEIO_H

void saveMoviesAndShows();     // written by M3
bool loadMoviesAndShows();     // written by M3

void saveUsers();              // waiting for M6
bool loadUsers();              // waiting for M6
void saveBookings();           // waiting for M6
bool loadBookings();           // waiting for M6

void saveAll();                // M1, after M6 finishes
bool loadAll();                // M1, after M6 finishes

#endif

// fileio.cpp - BONUS: save and load the data (not used yet)
//
// CHANGES (by M1 while joining, each edited line is marked with CHANGED):
//   - moved M3's save and load functions here: file I/O must stay out of main.cpp
//   - the price is saved with the movie, not the show: our plan keeps it in Movie
//   - title and genre are read as char arrays: no strings inside our structs
//   - NOT switched on yet: saving the seats without the bookings would make them disagree
#include <iostream>
#include <fstream>
#include "fileio.h"
#include "data.h"
using namespace std;

// ===================== M3: movies and shows =====================

// Each value is written on its own line, so reading back is easy.
void saveMoviesAndShows() {
    ofstream mf("movies.txt");
    mf << movieCount << "\n";
    for (int i = 0; i < movieCount; i++) {
        mf << movies[i].id << "\n"
           << movies[i].title << "\n"
           << movies[i].genre << "\n"
           << movies[i].duration << "\n"
           << movies[i].ticketPrice << "\n";       // CHANGED: the price is in Movie
    }
    mf.close();

    ofstream sf("shows.txt");
    sf << showCount << "\n";
    for (int i = 0; i < showCount; i++) {
        sf << shows[i].id << " " << shows[i].movieId << " " << shows[i].hall << " "
           << shows[i].hour << " " << shows[i].minute << "\n";   // CHANGED: no price here
        for (int r = 0; r < ROWS; r++) {          // seat map: one row per line
            for (int c = 0; c < COLS; c++) {
                sf << shows[i].seats[r][c];
            }
            sf << "\n";
        }
    }
    sf.close();
    cout << "Saved " << movieCount << " movies and " << showCount << " shows.\n";
}

bool loadMoviesAndShows() {
    ifstream mf("movies.txt");
    ifstream sf("shows.txt");
    if (!mf || !sf) return false;      // files don't exist yet

    mf >> movieCount;
    for (int i = 0; i < movieCount; i++) {
        mf >> movies[i].id;
        mf.ignore();                    // skip the end of the line
        mf.getline(movies[i].title, NAME_SIZE);     // CHANGED: title is a char array
        mf.getline(movies[i].genre, GENRE_SIZE);    // CHANGED: genre is a char array
        mf >> movies[i].duration >> movies[i].ticketPrice;   // CHANGED: the price is in Movie
    }

    sf >> showCount;
    for (int i = 0; i < showCount; i++) {
        sf >> shows[i].id >> shows[i].movieId >> shows[i].hall
           >> shows[i].hour >> shows[i].minute;   // CHANGED: no price here
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                sf >> shows[i].seats[r][c];
            }
        }
    }
    cout << "Loaded " << movieCount << " movies and " << showCount << " shows.\n";
    return true;
}

// ===================== M6: users and bookings (waiting for M6) =====================

// Will save the users array to a file
// Parameters: none
// Returns: nothing
void saveUsers() {
    cout << "TODO: saveUsers (M6)" << endl;
}

// Will load the users array from a file
// Parameters: none
// Returns: false until M6 writes it
bool loadUsers() {
    return false;
}

// Will save the bookings array to a file
// Parameters: none
// Returns: nothing
void saveBookings() {
    cout << "TODO: saveBookings (M6)" << endl;
}

// Will load the bookings array from a file
// Parameters: none
// Returns: false until M6 writes it
bool loadBookings() {
    return false;
}

// ===================== M1: all files (after M6 finishes) =====================

// Will save all the arrays
// Parameters: none
// Returns: nothing
void saveAll() {
    cout << "TODO: saveAll (M1, waiting for M6)" << endl;
}

// Will load all the arrays
// Parameters: none
// Returns: false for now, so preloadData() uses the sample data
bool loadAll() {
    return false;
}

// admin.cpp - add movies and shows (owner: M3)
//
// CHANGES (by M1 while joining, each edited line is marked with CHANGED):
//   - removed main(), the structs, the sample data and readInt(): they are shared now
//   - removed readText(): it returns a string, but title and genre are char arrays now,
//     so addMovie() uses the shared readString()
//   - removed the test viewMoviesAndShows(): M5 has the real one with the same name
//   - the ticket price is asked in addMovie(), not addShow(): our plan keeps it in Movie
//   - a free seat is FREE_SEAT ('O'), not '0': the whole team must use the same letter
//   - the hall is from 1 to 5, not 1 to 10: our plan says 5 halls
//   - added saveAll() after a new movie or show: the files must match the arrays
//   - moved runAdminSession() to main.cpp, and save / load to fileio.cpp
#include <iostream>
#include <string>
#include "admin.h"
#include "data.h"
#include "utils.h"
#include "fileio.h"
using namespace std;

// Reads a price, and asks again for letters or a price that is not more than 0.
// Parameters: prompt - the message to print
// Returns: the correct price
double readPrice(string prompt) {
    double x;
    while (true) {
        cout << prompt;
        cin >> x;
        // letters were typed: clear() turns cin on again, ignore() throws the wrong line away
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number.\n";
        } else if (x <= 0) {
            cout << "Price must be more than 0.\n";
        } else {
            // remove the Enter, so the next getline does not read an empty line
            cin.ignore(1000, '\n');
            return x;
        }
    }
}

// Prints a time like 9:5 as 09:05
void printTime(int hour, int minute) {
    // add a 0 before a number that has one digit
    if (hour < 10) cout << "0";
    cout << hour << ":";
    if (minute < 10) cout << "0";
    cout << minute;
}

// Returns the position of the movie in the array, or -1 if not found.
int findMovieById(int id) {
    for (int i = 0; i < movieCount; i++) {
        // we return the place in the array (i), not the id
        if (movies[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Returns true if the hall is already busy during the new show.
bool hallTimeClash(int hall, int hour, int minute, int duration) {
    // change the times to minutes from midnight, so they are easy to compare
    int newStart = hour * 60 + minute;      // e.g. 15:30 -> 930
    int newEnd   = newStart + duration;

    for (int i = 0; i < showCount; i++) {
        // shows in other halls can never clash
        if (shows[i].hall == hall) {
            int movieIndex = findMovieById(shows[i].movieId);
            int oldStart = shows[i].hour * 60 + shows[i].minute;
            int oldEnd   = oldStart + movies[movieIndex].duration;

            // Two shows clash if each one starts before the other ends
            if (newStart < oldEnd && oldStart < newEnd) {
                cout << "Clash with show " << shows[i].id << " ("
                     << movies[movieIndex].title << " at ";
                printTime(shows[i].hour, shows[i].minute);
                cout << ").\n";
                return true;
            }
        }
    }
    return false;
}

// Asks for a new movie and adds it at the end of the movies array.
// Parameters: none
// Returns: nothing
void addMovie() {
    if (movieCount == MAX_MOVIES) {
        cout << "Movie list is full.\n";
        return;
    }
    // fill a new movie, then copy it to the first empty place
    Movie m;
    m.id = movieCount + 1;
    readString("Title: ", m.title, NAME_SIZE);     // CHANGED: title is a char array
    readString("Genre: ", m.genre, GENRE_SIZE);    // CHANGED: genre is a char array
    m.duration = readInt("Duration (minutes): ", 1, 300);
    m.ticketPrice = readPrice("Ticket price: ");   // CHANGED: moved here from addShow()

    movies[movieCount] = m;
    movieCount++;
    saveAll();   // CHANGED: added, keeps the files up to date
    cout << "Movie added with ID " << m.id << ".\n";
}

// Asks for a new show and adds it at the end of the shows array.
// It leaves without adding anything if a step is wrong.
// Parameters: none
// Returns: nothing
void addShow() {
    if (showCount == MAX_SHOWS) {
        cout << "Show list is full.\n";
        return;
    }

    // 1) show the movies
    cout << "\nMovies:\n";
    for (int i = 0; i < movieCount; i++) {
        cout << "  [" << movies[i].id << "] " << movies[i].title
             << " (" << movies[i].duration << " min)\n";
    }

    // 2) pick a movie that exists
    int movieId = readInt("Movie ID: ", 1, 1000);
    int movieIndex = findMovieById(movieId);
    if (movieIndex == -1) {
        cout << "No movie with that ID.\n";
        return;
    }

    // 3) hall and time
    int hall   = readInt("Hall (1-5): ", 1, 5);    // CHANGED: was 1-10, our plan says 1-5
    int hour   = readInt("Hour (0-23): ", 0, 23);
    int minute = readInt("Minute (0-59): ", 0, 59);

    // 4) no clash
    if (hallTimeClash(hall, hour, minute, movies[movieIndex].duration)) {
        cout << "Hall is busy at that time. Show not added.\n";
        return;
    }

    // 5) price
    // CHANGED: moved to addMovie(), the price is in Movie

    // 6) create the show, every seat 'O'
    Show s;
    s.id = showCount + 1;
    s.movieId = movieId;
    s.hall = hall;
    s.hour = hour;
    s.minute = minute;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            s.seats[r][c] = FREE_SEAT;             // CHANGED: was '0'
        }
    }
    shows[showCount] = s;
    showCount++;
    saveAll();   // CHANGED: added, keeps the files up to date
    cout << "Show added with ID " << s.id << ".\n";
}

// Asks for a show id and prints its seats, for the admin.
// Parameters: none
// Returns: nothing
void printSeatMap() {
    int id = readInt("Show ID: ", 1, 1000);
    for (int i = 0; i < showCount; i++) {
        // print the map of this show, then leave the function
        if (shows[i].id == id) {
            cout << "\n    1 2 3 4 5 6 7 8\n";
            for (int r = 0; r < ROWS; r++) {
                // 'A' + 0 is A, 'A' + 1 is B ..., and char() prints it as a letter
                cout << "  " << char('A' + r) << " ";
                for (int c = 0; c < COLS; c++) {
                    cout << shows[i].seats[r][c] << " ";
                }
                cout << "\n";
            }
            return;
        }
    }
    // we only get here if the loop did not find the show
    cout << "No show with that ID.\n";
}

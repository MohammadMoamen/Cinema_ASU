// data.cpp - the shared arrays and the sample data (owner: M1)
#define _CRT_SECURE_NO_WARNINGS          // Visual Studio refuses strcpy without this
#include <cstring>
#include "data.h"
#include "fileio.h"
using namespace std;

// The real arrays. Each one has a counter, because usually not all its places are used.
// The used places are from 0 to counter - 1, so the counter is also the first empty place
Movie movies[MAX_MOVIES];
Show shows[MAX_SHOWS];
Booking bookings[MAX_BOOKINGS];
User users[MAX_USERS];
int movieCount = 0, showCount = 0, bookingCount = 0, userCount = 0;

// Adds one movie at the end of the movies array
// Parameters: the title, genre, duration in minutes and ticket price
// Returns: nothing
void addSampleMovie(const char title[], const char genre[], int duration, double price) {
    int i = movieCount;                  // first empty place
    movies[i].id = nextMovieId();
    // char arrays cannot be copied with =, so we use strcpy
    strcpy(movies[i].title, title);
    strcpy(movies[i].genre, genre);
    movies[i].duration = duration;
    movies[i].ticketPrice = price;
    movieCount++;
}

// Adds one show at the end of the shows array, with all seats free
// Parameters: the movie id, hall number, and start hour and minute
// Returns: nothing
void addSampleShow(int movieId, int hall, int hour, int minute) {
    int i = showCount;                   // first empty place
    shows[i].id = nextShowId();
    shows[i].movieId = movieId;
    shows[i].hall = hall;
    shows[i].hour = hour;
    shows[i].minute = minute;
    // every seat of a new show starts free
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) shows[i].seats[r][c] = FREE_SEAT;
    }
    showCount++;
}

// Adds one user at the end of the users array
// Parameters: the name, password and role (ADMIN or CUSTOMER)
// Returns: nothing
void addSampleUser(const char name[], const char password[], Role role) {
    int i = userCount;                   // first empty place
    users[i].id = nextUserId();
    strcpy(users[i].name, name);
    strcpy(users[i].password, password);
    users[i].role = role;
    userCount++;
}

// Fills the arrays when the program starts
// Parameters: none
// Returns: nothing
void preloadData() {
    if (loadAll()) return;               // saved files were found, no need for samples

    // the 3 movies the team tested with
    addSampleMovie("Inception", "Sci-Fi", 148, 80);                       // id 1
    addSampleMovie("The Lion King", "Animation", 88, 60);                 // id 2
    addSampleMovie("The Dark Knight", "Action", 152, 100);                // id 3

    // engineering, college and programming memes
    addSampleMovie("It Works On My Machine", "Comedy", 95, 75);           // id 4
    addSampleMovie("The Missing Semicolon", "Mystery", 110, 85);          // id 5
    addSampleMovie("404: Social Life Not Found", "Drama", 104, 70);       // id 6
    addSampleMovie("One Night Before The Final", "Horror", 120, 90);      // id 7
    addSampleMovie("Group Project: Solo Mission", "Action", 130, 95);     // id 8
    addSampleMovie("Infinite Loop Infinite Loop", "Thriller", 99, 65);    // id 9
    addSampleMovie("Engineers Who Sleep 8 Hours", "Fantasy", 90, 50);     // id 10

    addSampleShow(1, 1, 14, 0);          // movie id, hall, hour, minute
    addSampleShow(1, 2, 20, 0);
    addSampleShow(2, 1, 17, 0);
    addSampleShow(3, 3, 21, 0);
    addSampleShow(4, 1, 19, 0);
    addSampleShow(5, 2, 14, 30);
    addSampleShow(6, 2, 17, 0);
    addSampleShow(7, 3, 18, 0);
    addSampleShow(8, 4, 20, 0);
    addSampleShow(9, 4, 13, 0);
    addSampleShow(10, 3, 8, 0);          // 8 am, just like our lectures

    addSampleUser("admin", "admin123", ADMIN);
    addSampleUser("ali", "1234", CUSTOMER);
}

// Finds the id of the next new movie
// Parameters: none
// Returns: last id + 1, or 1 if there are no movies
int nextMovieId() {
    if (movieCount == 0) return 1;
    // the last movie always has the biggest id, because we only add at the end
    return movies[movieCount - 1].id + 1;
}

// Finds the id of the next new show
// Parameters: none
// Returns: last id + 1, or 1 if there are no shows
int nextShowId() {
    if (showCount == 0) return 1;
    return shows[showCount - 1].id + 1;
}

// Finds the id of the next new booking
// Parameters: none
// Returns: last id + 1, or 1 if there are no bookings
int nextBookingId() {
    if (bookingCount == 0) return 1;
    return bookings[bookingCount - 1].id + 1;
}

// Finds the id of the next new user
// Parameters: none
// Returns: last id + 1, or 1 if there are no users
int nextUserId() {
    if (userCount == 0) return 1;
    return users[userCount - 1].id + 1;
}

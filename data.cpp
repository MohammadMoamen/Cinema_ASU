// data.cpp - global arrays, sample data and id helpers (owner: M1)
#define _CRT_SECURE_NO_WARNINGS   // lets Visual Studio accept strcpy
#include <cstring>
#include "data.h"
#include "fileio.h"

// ---------- Global data ----------
Movie movies[MAX_MOVIES];
int movieCount = 0;

Show shows[MAX_SHOWS];
int showCount = 0;

Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

User users[MAX_USERS];
int userCount = 0;

// Adds one movie to the end of the movies array.
// Parameters: title, genre, duration in minutes, ticket price.
// Returns: nothing.
static void addSampleMovie(const char title[], const char genre[], int duration, double price) {
    int i = movieCount;   // position of the new movie
    movies[i].id = nextMovieId();
    strcpy(movies[i].title, title);
    strcpy(movies[i].genre, genre);
    movies[i].duration = duration;
    movies[i].ticketPrice = price;
    movieCount++;
}

// Adds one show to the end of the shows array with every seat free ('O').
// Parameters: movie id, hall number, start hour and minute.
// Returns: nothing.
static void addSampleShow(int movieId, int hall, int hour, int minute) {
    int i = showCount;    // position of the new show
    shows[i].id = nextShowId();
    shows[i].movieId = movieId;
    shows[i].hall = hall;
    shows[i].hour = hour;
    shows[i].minute = minute;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            shows[i].seats[r][c] = SEAT_FREE;
        }
    }
    showCount++;
}

// Adds one user to the end of the users array.
// Parameters: user name, password, true if the user is an admin.
// Returns: nothing.
static void addSampleUser(const char name[], const char password[], bool isAdmin) {
    int i = userCount;    // position of the new user
    users[i].id = nextUserId();
    strcpy(users[i].name, name);
    strcpy(users[i].password, password);
    users[i].isAdmin = isAdmin;
    userCount++;
}

// Fills the arrays with sample data. If saved files load correctly
// (loadAll returns true) the samples are skipped.
// Parameters: none. Returns: nothing.
void preloadData() {
    if (loadAll()) {
        return;
    }

    movieCount = 0;
    showCount = 0;
    bookingCount = 0;
    userCount = 0;

    addSampleMovie("The Last Orbit", "Sci-Fi", 128, 120.0);
    addSampleMovie("Laugh Lines", "Comedy", 95, 80.0);
    addSampleMovie("Nile Shadows", "Thriller", 110, 100.0);

    addSampleShow(1, 1, 14, 0);
    addSampleShow(1, 2, 18, 30);
    addSampleShow(2, 1, 17, 0);
    addSampleShow(3, 3, 21, 0);

    addSampleUser("admin", "admin123", true);
    addSampleUser("ali", "1234", false);
}

// Returns the id for a new movie: last movie id + 1, or 1 if the array is empty.
int nextMovieId() {
    if (movieCount == 0) {
        return 1;
    }
    return movies[movieCount - 1].id + 1;
}

// Returns the id for a new show: last show id + 1, or 1 if the array is empty.
int nextShowId() {
    if (showCount == 0) {
        return 1;
    }
    return shows[showCount - 1].id + 1;
}

// Returns the id for a new booking: last booking id + 1, or 1 if the array is empty.
int nextBookingId() {
    if (bookingCount == 0) {
        return 1;
    }
    return bookings[bookingCount - 1].id + 1;
}

// Returns the id for a new user: last user id + 1, or 1 if the array is empty.
int nextUserId() {
    if (userCount == 0) {
        return 1;
    }
    return users[userCount - 1].id + 1;
}

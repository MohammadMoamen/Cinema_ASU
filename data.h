// data.h - shared constants, structs and global arrays (owner: M1)
// Any change to this file needs a team vote.
#ifndef DATA_H
#define DATA_H

// ---------- Sizes ----------
const int ROWS = 5;                    // rows of seats in every hall
const int COLS = 8;                    // seats per row
const int MAX_MOVIES = 20;
const int MAX_SHOWS = 20;
const int MAX_BOOKINGS = 50;
const int MAX_USERS = 30;
const int MAX_SEATS_PER_BOOKING = 40;  // = ROWS * COLS
const int NAME_LEN = 50;

// Seat symbols used in Show.seats
const char SEAT_FREE = 'O';
const char SEAT_BOOKED = 'X';

// ---------- Structs ----------
struct Movie {
    int id;
    char title[NAME_LEN];
    char genre[30];
    int duration;          // minutes
    double ticketPrice;
};

struct Show {
    int id;
    int movieId;
    int hall;
    int hour;              // 0..23
    int minute;            // 0..59
    char seats[ROWS][COLS];  // 'O' = free, 'X' = booked
};

struct Seat {
    int row;               // 0-based
    int col;               // 0-based
};

struct Booking {
    int id;
    char customerName[NAME_LEN];
    int showId;
    Seat seats[MAX_SEATS_PER_BOOKING];
    int numSeats;
    double totalPrice;
    bool active;           // false after cancellation
};

struct User {
    int id;
    char name[NAME_LEN];
    char password[30];
    bool isAdmin;
};

// ---------- Global data (defined in data.cpp) ----------
extern Movie movies[MAX_MOVIES];
extern int movieCount;

extern Show shows[MAX_SHOWS];
extern int showCount;

extern Booking bookings[MAX_BOOKINGS];
extern int bookingCount;

extern User users[MAX_USERS];
extern int userCount;

// ---------- Functions ----------

// Fills the arrays with sample data (or loads saved files if they exist).
// Parameters: none. Returns: nothing.
void preloadData();

// Returns the id for a new movie: last movie id + 1, or 1 if there are none.
int nextMovieId();

// Returns the id for a new show: last show id + 1, or 1 if there are none.
int nextShowId();

// Returns the id for a new booking: last booking id + 1, or 1 if there are none.
int nextBookingId();

// Returns the id for a new user: last user id + 1, or 1 if there are none.
int nextUserId();

#endif // DATA_H

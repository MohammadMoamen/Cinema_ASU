// data.h - shared constants, structs and arrays (owner: M1)
// Any change to this file needs a team vote.
//
// CHANGES AFTER JOINING THE TEAM'S PARTS:
//   - NAME_LEN is now NAME_SIZE, added PASSWORD_SIZE: M2 and M4 use these names
//   - SEAT_FREE / SEAT_BOOKED are now FREE_SEAT / BOOKED_SEAT: M4 uses these names
//   - User.isAdmin is now User.role (enum Role): M2 uses it, and it is in our plan
//   - Booking.active is now Booking.status (enum BookingStatus): M4 uses it, and it is in our plan

// Include guard: stops this file from being added twice to the same .cpp file
#ifndef DATA_H
#define DATA_H

// Sizes and limits. We use these names instead of numbers, so a size is changed in one place
const int ROWS = 5, COLS = 8;                          // seats in every hall
const int MAX_MOVIES = 20, MAX_SHOWS = 20;
const int MAX_BOOKINGS = 50, MAX_USERS = 30;
const int MAX_SEATS_PER_BOOKING = 40;                  // ROWS * COLS
const int NAME_SIZE = 50, GENRE_SIZE = 30, PASSWORD_SIZE = 30;

// The two letters saved in a show's seat map
const char FREE_SEAT = 'O', BOOKED_SEAT = 'X';

// An enum gives names to numbers: ADMIN and ACTIVE are 0, CUSTOMER and CANCELLED are 1
enum Role { ADMIN, CUSTOMER };
enum BookingStatus { ACTIVE, CANCELLED };

// One movie. The price is here, so all the shows of a movie cost the same
struct Movie {
    int id;
    char title[NAME_SIZE];
    char genre[GENRE_SIZE];
    int duration;              // in minutes
    double ticketPrice;
};

// One show. It saves the id of its movie, so the movie's details are not copied
struct Show {
    int id;
    int movieId;
    int hall;
    int hour;                  // 0 to 23
    int minute;                // 0 to 59
    char seats[ROWS][COLS];    // 'O' free, 'X' booked
};

// The place of one seat. The customer sees row 0, col 0 as A1
struct Seat {
    int row;                   // starts from 0
    int col;                   // starts from 0
};

// One booking. A cancelled booking stays in the array, only its status changes
struct Booking {
    int id;
    char customerName[NAME_SIZE];
    int showId;
    Seat seats[MAX_SEATS_PER_BOOKING];
    int numSeats;
    double totalPrice;
    BookingStatus status;
};

// One account, for an admin or a customer
struct User {
    int id;
    char name[NAME_SIZE];
    char password[PASSWORD_SIZE];
    Role role;
};

// The shared arrays and their counters (they are created in data.cpp)
// extern means: this array exists in another file, do not create it again here
extern Movie movies[MAX_MOVIES];
extern int movieCount;
extern Show shows[MAX_SHOWS];
extern int showCount;
extern Booking bookings[MAX_BOOKINGS];
extern int bookingCount;
extern User users[MAX_USERS];
extern int userCount;

// Each function is explained in data.cpp
void addSampleMovie(const char title[], const char genre[], int duration, double price);
void addSampleShow(int movieId, int hall, int hour, int minute);
void addSampleUser(const char name[], const char password[], Role role);
void preloadData();
int nextMovieId();
int nextShowId();
int nextBookingId();
int nextUserId();

#endif

// booking.cpp - seat map, booking and tickets (owner: M4)
#include <iostream>
#include "booking.h"
#include "data.h"
#include "utils.h"
using namespace std;

// Prints the seat grid of one show ('O' free, 'X' booked).
// Parameters: showIndex - position of the show in shows[].
// Returns: nothing.
void displaySeatMap(int showIndex) {
    cout << "TODO: displaySeatMap (M4)\n";
    (void)showIndex;   // unused until implemented
}

// Lets the customer pick seats for a show and saves a new booking.
// Parameters: customerName - who is booking; showIndex - position in shows[].
// Returns: true if a booking was made.
bool bookSeats(const char customerName[], int showIndex) {
    cout << "TODO: bookSeats (M4)\n";
    (void)customerName; (void)showIndex;   // unused until implemented
    return false;
}

// Checks that row/col are inside the hall and the seat is free.
// Parameters: showIndex - position in shows[]; row, col - 0-based seat position.
// Returns: true if the seat can be booked.
bool isSeatValid(int showIndex, int row, int col) {
    cout << "TODO: isSeatValid (M4)\n";
    (void)showIndex; (void)row; (void)col;   // unused until implemented
    return false;
}

// Prints a ticket for one booking.
// Parameters: bookingIndex - position in bookings[].
// Returns: nothing.
void printTicket(int bookingIndex) {
    cout << "TODO: printTicket (M4)\n";
    (void)bookingIndex;   // unused until implemented
}

// booking.h - seat map, booking and tickets (owner: M4)
#ifndef BOOKING_H
#define BOOKING_H

// Prints the seat grid of one show ('O' free, 'X' booked).
// Parameters: showIndex - position of the show in shows[].
// Returns: nothing.
void displaySeatMap(int showIndex);

// Lets the customer pick seats for a show and saves a new booking.
// Parameters: customerName - who is booking; showIndex - position in shows[].
// Returns: true if a booking was made.
bool bookSeats(const char customerName[], int showIndex);

// Checks that row/col are inside the hall and the seat is free.
// Parameters: showIndex - position in shows[]; row, col - 0-based seat position.
// Returns: true if the seat can be booked.
bool isSeatValid(int showIndex, int row, int col);

// Prints a ticket for one booking.
// Parameters: bookingIndex - position in bookings[].
// Returns: nothing.
void printTicket(int bookingIndex);

#endif // BOOKING_H

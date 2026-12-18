// reports.cpp - cancellation, my bookings and admin reports (owner: M6)
#include <iostream>
#include "reports.h"
#include "data.h"
#include "utils.h"
using namespace std;

// Cancels one of this customer's bookings and frees its seats.
// Parameters: customerName - who is cancelling; bookingId - id of the booking.
// Returns: true if the booking was found, belonged to the customer and was cancelled.
bool cancelBooking(const char customerName[], int bookingId) {
    cout << "TODO: cancelBooking (M6)\n";
    (void)customerName; (void)bookingId;   // unused until implemented
    return false;
}

// Prints all active bookings of one customer.
// Parameters: customerName - whose bookings to show.
// Returns: nothing.
void viewMyBookings(const char customerName[]) {
    cout << "TODO: viewMyBookings (M6)\n";
    (void)customerName;   // unused until implemented
}

// Prints booked / total seats and percentage for every show.
// Returns: nothing.
void occupancyReport() {
    cout << "TODO: occupancyReport (M6)\n";
}

// Prints money earned per movie and in total (active bookings only).
// Returns: nothing.
void revenueReport() {
    cout << "TODO: revenueReport (M6)\n";
}

// Counts booked ('X') seats in one show.
// Parameters: showIndex - position in shows[].
// Returns: the number of booked seats.
int countBooked(int showIndex) {
    cout << "TODO: countBooked (M6)\n";
    (void)showIndex;   // unused until implemented
    return 0;
}

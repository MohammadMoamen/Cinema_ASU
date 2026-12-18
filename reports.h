// reports.h - cancellation, my bookings and admin reports (owner: M6)
#ifndef REPORTS_H
#define REPORTS_H

// Cancels one of this customer's bookings and frees its seats.
// Parameters: customerName - who is cancelling; bookingId - id of the booking.
// Returns: true if the booking was found, belonged to the customer and was cancelled.
bool cancelBooking(const char customerName[], int bookingId);

// Prints all active bookings of one customer.
// Parameters: customerName - whose bookings to show.
// Returns: nothing.
void viewMyBookings(const char customerName[]);

// Prints booked / total seats and percentage for every show.
// Returns: nothing.
void occupancyReport();

// Prints money earned per movie and in total (active bookings only).
// Returns: nothing.
void revenueReport();

// Counts booked ('X') seats in one show.
// Parameters: showIndex - position in shows[].
// Returns: the number of booked seats.
int countBooked(int showIndex);

#endif // REPORTS_H

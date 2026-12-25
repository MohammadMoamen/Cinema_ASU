// reports.h - my bookings, cancel and reports (owner: M6)
//
// CHANGES (by M1 while joining):
//   - cancelBooking() returns nothing: this is how M6 wrote it
//   - removed countBooked(): M6 counts the booked seats inside occupancyReport()
#ifndef REPORTS_H
#define REPORTS_H

void viewMyBookings(const char customerName[]);                  // prints the customer's active bookings
void cancelBooking(const char customerName[], int bookingId);    // frees the seats of one booking
void occupancyReport();                                          // booked and free seats of every show
void revenueReport();                                            // money from active bookings, per movie

#endif

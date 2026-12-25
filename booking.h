// booking.h - seat map, booking and tickets (owner: M4)
//
// CHANGES (by M1 while joining):
//   - bookSeats(), isSeatValid() and printTicket() have M4's parameters now
//   - added displayShows(), findShowIndexById(), countFreeSeats() and
//     viewCustomerBookings(): M4 wrote them and uses them
#ifndef BOOKING_H
#define BOOKING_H

#include "data.h"

// Each function is explained in booking.cpp
int findShowIndexById(int showId);
int countFreeSeats(int showIndex);
void displayShows();
void displaySeatMap(int showIndex);
bool isSeatValid(int row, int col);
void printTicket(const Booking& booking, const Movie& movie, const Show& show);
bool bookSeats(int showId, const char customerName[]);
void viewCustomerBookings(const char customerName[]);

#endif

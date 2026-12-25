// screens_customer.cpp - movies, seats, ticket and my bookings
#include <cstring>
#include "gui.h"
#include "../admin.h"
#include "../booking.h"
#include "../reports.h"
using namespace std;

const int SHOWS_IN_ROW = 3;              // show buttons beside each other in one movie card

// Finds the height of a movie card
// Parameters: movieIndex - the movie
// Returns: the height in pixels
int cardHeight(int movieIndex) {
    int count = countShows(movies[movieIndex].id);
    // the rows of buttons, rounded up: 4 shows need 2 rows. Each row is 50 pixels
    int h = 76 + (count + SHOWS_IN_ROW - 1) / SHOWS_IN_ROW * 50;
    if (h < 174) return 174;                             // the poster needs this much
    return h;
}

// Draws one movie with a button for each show. A click opens the seats of that show
// Parameters: app - the window's data, movieIndex - the movie, y - the top of the card
// Returns: nothing
void drawMovieCard(App& app, int movieIndex, int y) {
    Movie m = movies[movieIndex];
    int n = 0;                                           // shows drawn so far
    DrawRectangleRounded({ 40, (float)y, 920, (float)cardHeight(movieIndex) }, 0.06f, 8, PANEL);
    drawPoster(app, m.id, 52, y + 12, 100);
    labelFit(app, m.title, 176, y + 10, NORMAL, TEXT, 620);
    label(app, TextFormat("%s, %d min", m.genre, m.duration), 176, y + 38, SMALL, SOFT);
    const char* price = TextFormat("%.2f EGP", m.ticketPrice);
    // start at 940 minus the width, so all the prices end at the same place
    label(app, price, 940 - textWidth(app, price, NORMAL), y + 10, NORMAL, ACCENT);

    for (int i = 0; i < showCount; i++) {
        if (shows[i].movieId != m.id) continue;
        // % gives the column (0, 1, 2) and / gives the row
        int x = 176 + n % SHOWS_IN_ROW * 222, rowY = y + 68 + n / SHOWS_IN_ROW * 50;
        n++;
        int freeSeats = countFreeSeats(i);
        const char* text = TextFormat("%02d:%02d   Hall %d   %d free", shows[i].hour, shows[i].minute, shows[i].hall, freeSeats);
        if (freeSeats == 0) text = TextFormat("%02d:%02d   Hall %d   FULL", shows[i].hour, shows[i].minute, shows[i].hall);
        // goTo() clears the old screen first, then we save which show was clicked
        if (button(app, x, rowY, 212, 40, text, FACULTY)) {
            goTo(app, SEATS_SCREEN);
            app.showIndex = i;
        }
    }
    if (n == 0) label(app, "No shows yet", 176, y + 70, SMALL, SOFT);
}

// Draws all the movies that match the search, in a list that scrolls
// Parameters: app - the window's data, word - the search word, y, h - the place of the list
// Returns: nothing
void drawMovieList(App& app, const char word[], int y, int h) {
    char w[NAME_SIZE];                                   // a copy, because a click clears the search box
    strcpy(w, word);
    int total = 0;
    // add the heights of all the cards, so the list knows how far it can scroll
    for (int i = 0; i < movieCount; i++) if (movieMatches(i, w)) total += cardHeight(i) + 12;
    startList(app, y, h, total);
    // scrolling moves all the cards up
    int cardY = y - (int)app.scroll;
    for (int i = 0; i < movieCount; i++) {
        if (!movieMatches(i, w)) continue;
        drawMovieCard(app, i, cardY);
        cardY += cardHeight(i) + 12;
    }
    endList(app);
    if (total == 0) labelCenter(app, "No movies match your search.", WIDTH / 2, y + 60, NORMAL, SOFT);
}

// Draws the customer's main screen: search and the movies
// Parameters: app - the window's data
// Returns: nothing
void drawMovies(App& app) {
    topBar(app, "Movies", TextFormat("Welcome, %s", users[app.userIndex].name));
    // save the clicks here and use them at the end, after everything is drawn
    bool mine = button(app, 660, 20, 150, 44, "My bookings", FACULTY);
    bool logout = button(app, 822, 20, 138, 44, "Log out", FACULTY);
    textBox(app, 0, 40, 98, 920, "Search by title or genre, then click a show to choose seats", NAME_SIZE, false);
    drawMovieList(app, app.boxes[0], 184, HEIGHT - 184);
    if (mine) goTo(app, MY_BOOKINGS_SCREEN);
    if (logout) goTo(app, START_SCREEN);
}

// Draws one seat, and picks or leaves it when it is clicked
// Parameters: app - has the picked seats, r, c - the seat, canPick - false for the admin
// Returns: nothing
void drawSeat(App& app, int r, int c, bool canPick) {
    // each seat is 54 pixels, with 12 empty pixels after it
    int x = 86 + c * 66, y = 220 + r * 66;
    if (shows[app.showIndex].seats[r][c] == BOOKED_SEAT) {
        DrawRectangleRounded({ (float)x, (float)y, 54, 54 }, 0.3f, 8, PANEL);
        labelCenter(app, "X", x + 27, y + 16, NORMAL, SOFT);
        return;
    }
    // gold if it is picked, teal if it is free
    Color color = app.picked[r][c] ? ACCENT : SEAT;
    bool clicked = button(app, x, y, 54, 54, TextFormat("%c%d", 'A' + r, c + 1), color);
    // ! changes true to false and false to true, so a second click leaves the seat
    if (clicked && canPick) {
        app.picked[r][c] = !app.picked[r][c];
        app.message[0] = '\0';
    }
}

// Draws the names of the picked seats, 7 in each line
// Parameters: app - has the picked seats, x, y - the place
// Returns: nothing
void drawPickedNames(const App& app, int x, int y) {
    int n = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (!app.picked[r][c]) continue;
            label(app, TextFormat("%c%d", 'A' + r, c + 1), x + n % 7 * 38, y + n / 7 * 24, SMALL, ACCENT);
            n++;
        }
    }
    if (n == 0) label(app, "None yet", x, y, SMALL, SOFT);
}

// Draws the seat map and the price. The admin can only look
// Parameters: app - the window's data
// Returns: nothing
void drawSeats(App& app) {
    // collect what we need: the show, its movie, who is looking, and the price
    Show s = shows[app.showIndex];
    Movie m = movies[findMovieById(s.movieId)];
    bool customer = users[app.userIndex].role == CUSTOMER;
    int count = countPicked(app.picked);
    double discount = findDiscount(m.ticketPrice, count);

    topBar(app, m.title, TextFormat("Hall %d at %02d:%02d, %d of %d seats free", s.hall, s.hour, s.minute, countFreeSeats(app.showIndex), ROWS * COLS));
    // the cinema screen, then the seat map
    DrawRectangleRounded({ 130, 124, 428, 10 }, 1, 8, TEXT);
    labelCenter(app, "SCREEN", 344, 142, SMALL, SOFT);
    for (int c = 0; c < COLS; c++) labelCenter(app, TextFormat("%d", c + 1), 113 + c * 66, 190, SMALL, SOFT);
    for (int r = 0; r < ROWS; r++) {
        label(app, TextFormat("%c", 'A' + r), 54, 238 + r * 66, SMALL, SOFT);
        for (int c = 0; c < COLS; c++) drawSeat(app, r, c, customer);
    }
    // what each seat color means
    DrawRectangleRounded({ 86, 576, 24, 24 }, 0.3f, 8, SEAT);
    label(app, "Free", 120, 579, SMALL, SOFT);
    DrawRectangleRounded({ 200, 576, 24, 24 }, 0.3f, 8, PANEL);
    labelCenter(app, "X", 212, 579, SMALL, SOFT);
    label(app, "Booked", 234, 579, SMALL, SOFT);
    if (customer) DrawRectangleRounded({ 330, 576, 24, 24 }, 0.3f, 8, ACCENT);
    if (customer) label(app, "Your choice", 364, 579, SMALL, SOFT);

    // the admin sees a back button and the poster, then we leave, so there is no booking part
    if (!customer) {
        if (button(app, 660, 124, 300, 48, "Back", FACULTY)) goTo(app, ADMIN_SCREEN);
        drawPoster(app, m.id, 660, 192, 272);
        return;
    }
    // the panel on the right: the chosen seats, the price and the discount
    DrawRectangleRounded({ 660, 124, 300, 476 }, 0.05f, 8, PANEL);
    label(app, TextFormat("Seats chosen: %d", count), 680, 140, NORMAL, TEXT);
    drawPickedNames(app, 680, 174);
    label(app, TextFormat("%d x %.2f EGP", count, m.ticketPrice), 680, 334, SMALL, SOFT);
    if (count >= 4) label(app, TextFormat("10%% discount: -%.2f EGP", discount), 680, 360, SMALL, GOOD);
    else label(app, "10% off for 4 seats or more", 680, 360, SMALL, SOFT);
    label(app, TextFormat("Total: %.2f EGP", m.ticketPrice * count - discount), 680, 392, NORMAL, ACCENT);
    bool confirm = button(app, 680, 476, 260, 48, "Confirm booking", ACCENT);
    bool back = button(app, 680, 534, 260, 48, "Back to movies", FACULTY);
    drawMessage(app, 660, 616);

    // saveBooking() checks and saves. It gives -1 and writes the problem if nothing was booked
    if (confirm) {
        int b = saveBooking(app.showIndex, users[app.userIndex].name, app.picked, app.message);
        app.goodMessage = false;
        if (b != -1) {
            goTo(app, TICKET_SCREEN);
            app.bookingIndex = b;
        }
    }
    if (back) goTo(app, MOVIES_SCREEN);
}

// Draws the seat names of a booking, 10 in each line
// Parameters: app - has the fonts, b - the booking, x, y - the place
// Returns: nothing
void drawBookingSeats(const App& app, const Booking& b, int x, int y) {
    for (int i = 0; i < b.numSeats; i++) {
        label(app, TextFormat("%c%d", 'A' + b.seats[i].row, b.seats[i].col + 1), x + i % 10 * 38, y + i / 10 * 24, SMALL, TEXT);
    }
}

// Draws one line of the ticket
// Parameters: app - has the fonts, name - the left text, value - the right text, y - the place
// Returns: nothing
void ticketLine(const App& app, const char name[], const char value[], int y) {
    label(app, name, 420, y, SMALL, SOFT);
    labelFit(app, value, 520, y, SMALL, TEXT, 290);
}

// Draws the ticket of the new booking
// Parameters: app - the window's data
// Returns: nothing
void drawTicket(App& app) {
    // booking -> show -> movie: each one saves the id of the next one
    const Booking& b = bookings[app.bookingIndex];
    Show s = shows[findShowIndexById(b.showId)];
    Movie m = movies[findMovieById(s.movieId)];
    topBar(app, "Booking confirmed", "Enjoy the movie!");
    DrawRectangleRounded({ 160, 130, 680, 420 }, 0.05f, 8, PANEL);
    drawPoster(app, m.id, 180, 170, 220);
    labelFit(app, m.title, 420, 154, NORMAL, ACCENT, 400);
    DrawLine(420, 192, 820, 192, LINES);
    ticketLine(app, "Booking", TextFormat("%d", b.id), 210);
    ticketLine(app, "Customer", b.customerName, 240);
    ticketLine(app, "Hall", TextFormat("%d", s.hall), 270);
    ticketLine(app, "Time", TextFormat("%02d:%02d", s.hour, s.minute), 300);
    ticketLine(app, "Tickets", TextFormat("%d", b.numSeats), 330);
    drawBookingSeats(app, b, 420, 364);
    DrawLine(420, 476, 820, 476, LINES);
    label(app, TextFormat("Total: %.2f EGP", b.totalPrice), 420, 496, NORMAL, ACCENT);
    // else if, because after the first click this screen is already closed
    if (button(app, 160, 570, 330, 48, "My bookings", FACULTY)) goTo(app, MY_BOOKINGS_SCREEN);
    else if (button(app, 510, 570, 330, 48, "Back to movies", ACCENT)) goTo(app, MOVIES_SCREEN);
}

// Checks if a booking should be in the customer's list
// Parameters: app - has the user, i - the booking
// Returns: true if it is theirs and still active
bool isMyBooking(const App& app, int i) {
    return bookings[i].status == ACTIVE && strcmp(bookings[i].customerName, users[app.userIndex].name) == 0;
}

// Finds the height of a booking card, 10 seats in each line
// Parameters: b - the booking
// Returns: the height in pixels
int bookingHeight(const Booking& b) {
    return 98 + (b.numSeats + 9) / 10 * 24;              // 1 line of seats still fits the poster
}

// Draws the customer's active bookings. Two clicks on a button cancel the booking
// Parameters: app - the window's data
// Returns: nothing
void drawMyBookings(App& app) {
    topBar(app, "My bookings", users[app.userIndex].name);
    drawMessage(app, 400, 34);
    bool back = button(app, 780, 20, 180, 44, "Back to movies", FACULTY);

    // first find the height of all the cards, for the scroll
    int total = 0;
    for (int i = 0; i < bookingCount; i++) if (isMyBooking(app, i)) total += bookingHeight(bookings[i]) + 12;
    startList(app, 104, HEIGHT - 104, total);
    int y = 104 - (int)app.scroll;
    for (int i = 0; i < bookingCount; i++) {
        if (!isMyBooking(app, i)) continue;
        // b is another name for this booking (a reference), not a copy
        const Booking& b = bookings[i];
        Show s = shows[findShowIndexById(b.showId)];
        DrawRectangleRounded({ 40, (float)y, 920, (float)bookingHeight(b) }, 0.06f, 8, PANEL);
        drawPoster(app, s.movieId, 52, y + 12, 65);
        labelFit(app, movies[findMovieById(s.movieId)].title, 140, y + 12, NORMAL, TEXT, 640);
        label(app, TextFormat("Booking %d, hall %d at %02d:%02d, tickets: %d", b.id, s.hall, s.hour, s.minute, b.numSeats), 140, y + 42, SMALL, SOFT);
        const char* price = TextFormat("%.2f EGP", b.totalPrice);
        label(app, price, 940 - textWidth(app, price, NORMAL), y + 12, NORMAL, ACCENT);
        drawBookingSeats(app, b, 140, y + 76);
        bool sure = app.cancelId == b.id;                // it was clicked once before
        if (button(app, 750, y + 62, 190, 40, sure ? "Click again to cancel" : "Cancel booking", sure ? BAD : FACULTY)) {
            // first click: remember the id. Second click: cancel it. The button changes its text and color
            if (sure) {
                cancelBooking(users[app.userIndex].name, b.id);      // M6's function
                setMessage(app, TextFormat("Booking %d was cancelled.", b.id), true);
                app.cancelId = 0;
            }
            else app.cancelId = b.id;
        }
        y += bookingHeight(b) + 12;
    }
    endList(app);
    if (total == 0) labelCenter(app, "You have no active bookings yet.", WIDTH / 2, 220, NORMAL, SOFT);
    if (back) goTo(app, MOVIES_SCREEN);
}

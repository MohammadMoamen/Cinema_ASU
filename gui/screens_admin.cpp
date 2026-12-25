// screens_admin.cpp - the admin's main screen, add movie and add show
#include "gui.h"
#include "../admin.h"
#include "../booking.h"
using namespace std;

// Draws the admin's main screen: all the movies and their shows
// Parameters: app - the window's data
// Returns: nothing
void drawAdmin(App& app) {
    topBar(app, "Admin", TextFormat("%d movies and %d shows", movieCount, showCount));
    bool movie = button(app, 418, 20, 128, 44, "Add movie", ACCENT);
    bool show = button(app, 556, 20, 128, 44, "Add show", ACCENT);
    bool reports = button(app, 694, 20, 128, 44, "Reports", FACULTY);
    bool logout = button(app, 832, 20, 128, 44, "Log out", FACULTY);
    drawMovieList(app, "", 104, HEIGHT - 104);
    if (movie) goTo(app, ADD_MOVIE_SCREEN);
    if (show) { goTo(app, ADD_SHOW_SCREEN); app.movieId = app.hall = 0; }
    if (reports) { goTo(app, REPORTS_SCREEN); app.showMoney = false; }
    if (logout) goTo(app, START_SCREEN);
}

// Draws the form for a new movie
// Parameters: app - the window's data
// Returns: nothing
void drawAddMovie(App& app) {
    topBar(app, "Add movie", TextFormat("%d of %d movies used", movieCount, MAX_MOVIES));
    textBox(app, 0, 250, 120, 500, "Title", NAME_SIZE, false);
    textBox(app, 1, 250, 206, 500, "Genre", GENRE_SIZE, false);
    textBox(app, 2, 250, 292, 240, "Duration in minutes (1 to 300)", 10, false);
    textBox(app, 3, 510, 292, 240, "Ticket price in EGP", 10, false);
    drawMessage(app, 250, 374);
    bool back = button(app, 250, 410, 240, 48, "Back", FACULTY);
    bool save = button(app, 510, 410, 240, 48, "Save movie", ACCENT) || IsKeyPressed(KEY_ENTER);

    if (save) {
        bool saved = saveMovie(app.boxes[0], app.boxes[1], app.boxes[2], app.boxes[3], app.message);
        app.goodMessage = saved;
        for (int i = 0; saved && i < MAX_BOXES; i++) app.boxes[i][0] = '\0';      // ready for another movie
    }
    if (back) goTo(app, ADMIN_SCREEN);
}

// Draws the form for a new show
// Parameters: app - the window's data
// Returns: nothing
void drawAddShow(App& app) {
    topBar(app, "Add show", TextFormat("%d of %d shows used", showCount, MAX_SHOWS));
    label(app, "Movie", 40, 104, SMALL, SOFT);
    for (int i = 0; i < movieCount; i++) {                          // 2 columns, 10 movies in each
        int x = 40 + i / 10 * 270, y = 132 + i % 10 * 54;
        bool chosen = movies[i].id == app.movieId;
        if (button(app, x, y, 260, 46, "", chosen ? ACCENT : PANEL)) app.movieId = movies[i].id;
        labelFit(app, movies[i].title, x + 12, y + 14, SMALL, chosen ? BACK : TEXT, 236);
    }

    label(app, "Hall", 620, 104, SMALL, SOFT);
    for (int h = 1; h <= 5; h++) {
        if (button(app, 620 + (h - 1) * 69, 132, 62, 46, TextFormat("%d", h), app.hall == h ? ACCENT : FACULTY)) app.hall = h;
    }
    textBox(app, 0, 620, 204, 162, "Hour (0 to 23)", 3, false);
    textBox(app, 1, 797, 204, 162, "Minute (0 to 59)", 3, false);
    drawMessage(app, 620, 290);
    bool back = button(app, 620, 326, 162, 48, "Back", FACULTY);
    bool save = button(app, 797, 326, 162, 48, "Save show", ACCENT) || IsKeyPressed(KEY_ENTER);

    if (save) app.goodMessage = saveShow(app.movieId, app.hall, app.boxes[0], app.boxes[1], app.message);
    if (back) goTo(app, ADMIN_SCREEN);
}

// Draws the booked seats of every show, with a bar for each one
// Parameters: app - the window's data
// Returns: nothing
void drawOccupancy(App& app) {
    const int SEATS = ROWS * COLS;
    int booked = 0;
    for (int i = 0; i < showCount; i++) booked += SEATS - countFreeSeats(i);
    double percent = showCount == 0 ? 0 : 100.0 * booked / (showCount * SEATS);
    label(app, TextFormat("All shows: %d of %d seats booked, %.1f%%", booked, showCount * SEATS, percent), 40, 108, NORMAL, ACCENT);

    startList(app, 152, HEIGHT - 152, showCount * 64);
    for (int i = 0; i < showCount; i++) {
        int y = 152 + i * 64 - (int)app.scroll;
        int count = SEATS - countFreeSeats(i);
        DrawRectangleRounded({ 40, (float)y, 920, 54 }, 0.15f, 8, PANEL);
        labelFit(app, movies[findMovieById(shows[i].movieId)].title, 60, y + 16, NORMAL, TEXT, 360);
        label(app, TextFormat("Hall %d at %02d:%02d", shows[i].hall, shows[i].hour, shows[i].minute), 440, y + 18, SMALL, SOFT);
        DrawRectangle(590, y + 20, 160, 14, BACK);
        DrawRectangle(590, y + 20, 160 * count / SEATS, 14, ACCENT);
        label(app, TextFormat("%d booked, %d free, %.1f%%", count, SEATS - count, 100.0 * count / SEATS), 766, y + 18, SMALL, TEXT);
    }
    endList(app);
}

// Draws the money of every movie. Cancelled bookings are not counted
// Parameters: app - the window's data
// Returns: nothing
void drawRevenue(App& app) {
    double sum = 0;
    for (int i = 0; i < movieCount; i++) sum += movieRevenue(movies[i].id);
    label(app, TextFormat("Total revenue: %.2f EGP", sum), 40, 108, NORMAL, ACCENT);

    startList(app, 152, HEIGHT - 152, movieCount * 64);
    for (int i = 0; i < movieCount; i++) {
        int y = 152 + i * 64 - (int)app.scroll;
        DrawRectangleRounded({ 40, (float)y, 920, 54 }, 0.15f, 8, PANEL);
        labelFit(app, movies[i].title, 60, y + 16, NORMAL, TEXT, 480);
        label(app, TextFormat("Tickets: %d", movieTickets(movies[i].id)), 590, y + 18, SMALL, SOFT);
        const char* money = TextFormat("%.2f EGP", movieRevenue(movies[i].id));
        label(app, money, 940 - textWidth(app, money, NORMAL), y + 16, NORMAL, TEXT);
    }
    endList(app);
}

// Draws the reports screen, with a button for each report
// Parameters: app - the window's data
// Returns: nothing
void drawReports(App& app) {
    topBar(app, "Reports", app.showMoney ? "Revenue" : "Occupancy");
    bool seats = button(app, 536, 20, 134, 44, "Occupancy", app.showMoney ? FACULTY : ACCENT);
    bool money = button(app, 680, 20, 134, 44, "Revenue", app.showMoney ? ACCENT : FACULTY);
    bool back = button(app, 824, 20, 136, 44, "Back", FACULTY);
    if (app.showMoney) drawRevenue(app);
    else drawOccupancy(app);
    if (seats || money) { app.showMoney = money; app.scroll = 0; }
    if (back) goTo(app, ADMIN_SCREEN);
}

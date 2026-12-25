// screens_admin.cpp - the admin's main screen, add movie and add show
#include "gui.h"
using namespace std;

// Draws the admin's main screen: all the movies and their shows
// Parameters: app - the window's data
// Returns: nothing
void drawAdmin(App& app) {
    topBar(app, "Admin", TextFormat("%d movies and %d shows. Click a show to see its seats", movieCount, showCount));
    bool movie = button(app, 536, 20, 134, 44, "Add movie", ACCENT);
    bool show = button(app, 680, 20, 134, 44, "Add show", ACCENT);
    bool logout = button(app, 824, 20, 136, 44, "Log out", FACULTY);
    drawMovieList(app, "", 104, HEIGHT - 104);
    if (movie) goTo(app, ADD_MOVIE_SCREEN);
    if (show) { goTo(app, ADD_SHOW_SCREEN); app.movieId = app.hall = 0; }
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

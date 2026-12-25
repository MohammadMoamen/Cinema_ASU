// gui_main.cpp - starts the window version of ASU CINEMA SYSTEM
#include "gui.h"
using namespace std;

// Opens the window and draws the current screen until the user exits
// Parameters: none
// Returns: 0 when the program ends
int main() {

    App app = {};
    ChangeDirectory(GetApplicationDirectory());          // the saved files stay beside the exe
    preloadData();
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(WIDTH, HEIGHT, "ASU CINEMA SYSTEM");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);                                // Esc should not close the program
    loadFonts(app);
    loadImages(app);
    if (app.faculty.id != 0) {                           // the small icon of the window
        Image icon = LoadImageFromTexture(app.faculty);
        SetWindowIcon(icon);
        UnloadImage(icon);
    }
    goTo(app, OPENING_SCREEN);
    app.clickArea = { 0, 0, (float)WIDTH, (float)HEIGHT };

    while (!WindowShouldClose() && !app.quit) {
        if (IsKeyPressed(KEY_TAB) && app.boxCount > 0) app.focus = (app.focus + 1) % app.boxCount;
        BeginDrawing();
        ClearBackground(BACK);
        switch (app.screen) {
            case OPENING_SCREEN: drawOpening(app); break;
            case START_SCREEN: drawStart(app); break;
            case ADMIN_LOGIN_SCREEN: drawAdminLogin(app); break;
            case CUSTOMER_LOGIN_SCREEN: drawCustomerLogin(app); break;
            case MOVIES_SCREEN: drawMovies(app); break;
            case SEATS_SCREEN: drawSeats(app); break;
            case TICKET_SCREEN: drawTicket(app); break;
            case MY_BOOKINGS_SCREEN: drawMyBookings(app); break;
            case ADMIN_SCREEN: drawAdmin(app); break;
            case ADD_MOVIE_SCREEN: drawAddMovie(app); break;
            case ADD_SHOW_SCREEN: drawAddShow(app); break;
            case REPORTS_SCREEN: drawReports(app); break;
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;

}

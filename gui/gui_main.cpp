// gui_main.cpp - starts the window version of ASU CINEMA SYSTEM
#include "gui.h"
using namespace std;

// Opens the window and draws the current screen until the user exits
// Parameters: none
// Returns: 0 when the program ends
int main() {

    // {} starts everything in app with 0, so no value is random
    App app = {};
    ChangeDirectory(GetApplicationDirectory());          // the saved files stay beside the exe
    preloadData();
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    // open the window, 60 frames each second
    InitWindow(WIDTH, HEIGHT, "ASU CINEMA SYSTEM");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);                                // Esc should not close the program
    // fonts and images can only be loaded after the window is open
    loadFonts(app);
    loadImages(app);
    if (app.faculty.id != 0) {                           // the small icon of the window
        Image icon = LoadImageFromTexture(app.faculty);
        SetWindowIcon(icon);
        UnloadImage(icon);
    }
    goTo(app, OPENING_SCREEN);
    app.clickArea = { 0, 0, (float)WIDTH, (float)HEIGHT };

    // The main loop. Each turn draws one frame: the full screen is drawn again 60 times a second.
    // It ends when the user closes the window or clicks Exit
    while (!WindowShouldClose() && !app.quit) {
        // Tab moves to the next text box, and % goes back to the first after the last
        if (IsKeyPressed(KEY_TAB) && app.boxCount > 0) app.focus = (app.focus + 1) % app.boxCount;
        // everything between BeginDrawing and EndDrawing appears in the window together
        BeginDrawing();
        ClearBackground(BACK);
        // draw only the screen that is open now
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

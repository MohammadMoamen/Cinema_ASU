// screens_login.cpp - the opening picture, the start screen and the two log in screens
#include "gui.h"
#include "../auth.h"
using namespace std;

// Shows the Absolute ASU picture for 2.5 seconds, then opens the start screen.
// A click or any key skips it
// Parameters: app - the window's data
// Returns: nothing
void drawOpening(App& app) {
    const float FADE = 0.4f, END = 2.5f;                 // in seconds
    bool skip = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || GetKeyPressed() != 0;
    // GetFrameTime() is the time of the last frame, so adding it each frame counts the seconds
    app.time += GetFrameTime();
    if (skip || app.time > END || app.opening.id == 0) { goTo(app, START_SCREEN); return; }

    float light = 1;                                     // 0 is hidden, 1 is fully shown
    // the picture appears slowly at the start, and disappears slowly at the end
    if (app.time < FADE) light = app.time / FADE;
    if (app.time > END - FADE) light = (END - app.time) / FADE;
    DrawTexture(app.opening, 0, 0, Fade(WHITE, light));
}

// Draws the start menu: Admin, Customer or Exit
// Parameters: app - the window's data
// Returns: nothing
void drawStart(App& app) {
    // 20 small circles in two colors, at the top and the bottom
    for (int i = 0; i < 20; i++) DrawCircle(25 + i * 50, 30, 7, i % 2 == 0 ? ACCENT : LINES);     // cinema lights
    for (int i = 0; i < 20; i++) DrawCircle(25 + i * 50, HEIGHT - 30, 7, i % 2 == 0 ? LINES : ACCENT);
    drawPoster(app, 1, 40, 62, 188);
    drawPoster(app, 4, 40, 356, 188);
    drawPoster(app, 6, 772, 62, 188);
    drawPoster(app, 7, 772, 356, 188);

    if (app.logo.id != 0) {                              // the cinema logo, or its name if there is no image
        float h = 300.0f * app.logo.height / app.logo.width;
        drawFaculty(app, 445, 66, 110);
        DrawTexturePro(app.logo, { 0, 0, (float)app.logo.width, (float)app.logo.height }, { 350, 235 - h / 2, 300, h }, { 0, 0 }, 0, WHITE);
    }
    else {
        drawFaculty(app, 430, 66, 140);
        labelCenter(app, "ASU CINEMA SYSTEM", WIDTH / 2, 226, BIG, ACCENT);
    }
    DrawRectangle(440, 292, 60, 3, FACULTY);             // a line in the two brand colors
    DrawRectangle(500, 292, 60, 3, ACCENT);
    // a button is drawn and checked in the same line
    if (button(app, 350, 330, 300, 56, "Customer", ACCENT)) goTo(app, CUSTOMER_LOGIN_SCREEN);
    if (button(app, 350, 402, 300, 56, "Admin", FACULTY)) { goTo(app, ADMIN_LOGIN_SCREEN); app.tries = 0; }
    if (button(app, 350, 474, 300, 56, "Exit", PANEL)) app.quit = true;
    labelCenter(app, app.message, WIDTH / 2, 556, SMALL, app.goodMessage ? GOOD : BAD);
}

// Draws the admin log in. After 3 wrong tries it goes back to the start (same as M2)
// Parameters: app - the window's data
// Returns: nothing
void drawAdminLogin(App& app) {
    topBar(app, "Admin log in", "You have 3 tries");
    // what is typed in box 0 is in app.boxes[0], and box 1 in app.boxes[1]
    textBox(app, 0, 300, 180, 400, "Admin name", NAME_SIZE, false);
    textBox(app, 1, 300, 270, 400, "Password", PASSWORD_SIZE, true);
    drawMessage(app, 300, 350);
    bool back = button(app, 300, 390, 190, 48, "Back", FACULTY);
    bool login = button(app, 510, 390, 190, 48, "Log in", ACCENT) || IsKeyPressed(KEY_ENTER);

    // checkLogin() and findUserByName() are M2's functions
    if (login && checkLogin(app.boxes[0], app.boxes[1], ADMIN)) {
        app.userIndex = findUserByName(app.boxes[0]);
        goTo(app, ADMIN_SCREEN);
    }
    else if (login) {
        app.tries++;
        app.boxes[1][0] = '\0';                          // type the password again
        setMessage(app, TextFormat("Wrong name or password. Tries left: %d", 3 - app.tries), false);
        if (app.tries == 3) {
            goTo(app, START_SCREEN);
            setMessage(app, "3 wrong tries. Back to the start.", false);
        }
    }
    else if (back) goTo(app, START_SCREEN);
}

// Draws the customer log in and sign up
// Parameters: app - the window's data
// Returns: nothing
void drawCustomerLogin(App& app) {
    topBar(app, "Customer", "Log in, or type a new name and password to sign up");
    // the same two boxes are used to log in and to sign up
    textBox(app, 0, 300, 180, 400, "Name", NAME_SIZE, false);
    textBox(app, 1, 300, 270, 400, "Password", PASSWORD_SIZE, true);
    drawMessage(app, 300, 350);
    bool create = button(app, 300, 390, 190, 48, "Sign up", FACULTY);
    bool login = button(app, 510, 390, 190, 48, "Log in", ACCENT) || IsKeyPressed(KEY_ENTER);

    // remember who logged in, then open the movies
    if (login && checkLogin(app.boxes[0], app.boxes[1], CUSTOMER)) {
        app.userIndex = findUserByName(app.boxes[0]);
        goTo(app, MOVIES_SCREEN);
    }
    else if (login) setMessage(app, "Wrong name or password.", false);
    else if (create) app.goodMessage = signUp(app.boxes[0], app.boxes[1], app.message);
    if (button(app, 300, 454, 400, 48, "Back", PANEL)) goTo(app, START_SCREEN);
}

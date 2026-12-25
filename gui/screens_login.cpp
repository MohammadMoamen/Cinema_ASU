// screens_login.cpp - the start screen and the two log in screens
#include "gui.h"
#include "../auth.h"
using namespace std;

// Draws the first screen: Admin, Customer or Exit
// Parameters: app - the window's data
// Returns: nothing
void drawStart(App& app) {
    for (int i = 0; i < 20; i++) DrawCircle(25 + i * 50, 30, 7, i % 2 == 0 ? ACCENT : LINES);     // cinema lights
    for (int i = 0; i < 20; i++) DrawCircle(25 + i * 50, HEIGHT - 30, 7, i % 2 == 0 ? LINES : ACCENT);
    labelCenter(app, "ASU CINEMA SYSTEM", WIDTH / 2, 170, BIG, ACCENT);
    labelCenter(app, "Who is using the system?", WIDTH / 2, 230, NORMAL, SOFT);
    if (button(app, 350, 300, 300, 56, "Customer", ACCENT)) goTo(app, CUSTOMER_LOGIN_SCREEN);
    if (button(app, 350, 372, 300, 56, "Admin", LINES)) { goTo(app, ADMIN_LOGIN_SCREEN); app.tries = 0; }
    if (button(app, 350, 444, 300, 56, "Exit", PANEL)) app.quit = true;
    labelCenter(app, app.message, WIDTH / 2, 530, SMALL, app.goodMessage ? GOOD : BAD);
}

// Draws the admin log in. After 3 wrong tries it goes back to the start (same as M2)
// Parameters: app - the window's data
// Returns: nothing
void drawAdminLogin(App& app) {
    topBar(app, "Admin log in", "You have 3 tries");
    textBox(app, 0, 300, 180, 400, "Admin name", NAME_SIZE, false);
    textBox(app, 1, 300, 270, 400, "Password", PASSWORD_SIZE, true);
    drawMessage(app, 300, 350);
    bool back = button(app, 300, 390, 190, 48, "Back", LINES);
    bool login = button(app, 510, 390, 190, 48, "Log in", ACCENT) || IsKeyPressed(KEY_ENTER);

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
    textBox(app, 0, 300, 180, 400, "Name", NAME_SIZE, false);
    textBox(app, 1, 300, 270, 400, "Password", PASSWORD_SIZE, true);
    drawMessage(app, 300, 350);
    bool create = button(app, 300, 390, 190, 48, "Sign up", LINES);
    bool login = button(app, 510, 390, 190, 48, "Log in", ACCENT) || IsKeyPressed(KEY_ENTER);

    if (login && checkLogin(app.boxes[0], app.boxes[1], CUSTOMER)) {
        app.userIndex = findUserByName(app.boxes[0]);
        goTo(app, MOVIES_SCREEN);
    }
    else if (login) setMessage(app, "Wrong name or password.", false);
    else if (create) app.goodMessage = signUp(app.boxes[0], app.boxes[1], app.message);
    if (button(app, 300, 454, 400, 48, "Back", PANEL)) goTo(app, START_SCREEN);
}

// widgets.cpp - buttons, text boxes, text and lists for the window version
#define _CRT_SECURE_NO_WARNINGS          // Visual Studio refuses strcpy without this
#include <cstring>
#include "gui.h"
using namespace std;

// Loads one font in three sizes. If Windows does not have it, raylib's own font is used
// Parameters: app - gets the three fonts
// Returns: nothing
void loadFonts(App& app) {
    // start with raylib's font, then change it if the Windows font is found
    app.small = app.normal = app.big = GetFontDefault();
    if (!FileExists("C:/Windows/Fonts/segoeui.ttf")) return;
    app.small = LoadFontEx("C:/Windows/Fonts/segoeui.ttf", SMALL, 0, 0);
    app.normal = LoadFontEx("C:/Windows/Fonts/segoeui.ttf", NORMAL, 0, 0);
    if (FileExists("C:/Windows/Fonts/segoeuib.ttf")) app.big = LoadFontEx("C:/Windows/Fonts/segoeuib.ttf", BIG, 0, 0);
}

// Opens another screen and clears what was typed, picked and scrolled
// Parameters: app - the window's data, screen - the screen to open
// Returns: nothing
void goTo(App& app, Screen screen) {
    app.screen = screen;
    app.scroll = 0;
    app.focus = -1;
    app.boxCount = 0;
    app.cancelId = 0;
    // '\0' in the first place makes a text empty
    app.message[0] = '\0';
    for (int i = 0; i < MAX_BOXES; i++) app.boxes[i][0] = '\0';
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) app.picked[r][c] = false;
    }
}

// Saves the message that the screen will show
// Parameters: app - the window's data, text - the message, good - true for green, false for red
// Returns: nothing
void setMessage(App& app, const char text[], bool good) {
    strcpy(app.message, text);
    app.goodMessage = good;
}

// Chooses the font for a text size
// Parameters: app - has the fonts, size - SMALL, NORMAL or BIG
// Returns: the font
Font pickFont(const App& app, int size) {
    if (size == SMALL) return app.small;
    if (size == NORMAL) return app.normal;
    return app.big;
}

// Measures a text
// Parameters: app - has the fonts, text - the text, size - its size
// Returns: the width in pixels
int textWidth(const App& app, const char text[], int size) {
    // MeasureTextEx gives the width (x) and the height (y), we need only the width
    return (int)MeasureTextEx(pickFont(app, size), text, size, 0).x;
}

// Prints a text in the window
// Parameters: app - has the fonts, text - the text, x, y - the top left corner, size, color
// Returns: nothing
void label(const App& app, const char text[], int x, int y, int size, Color color) {
    DrawTextEx(pickFont(app, size), text, { (float)x, (float)y }, size, 0, color);
}

// Prints a text, and cuts it with ... if it is too wide
// Parameters: same as label, maxWidth - the most pixels it can take
// Returns: nothing
void labelFit(const App& app, const char text[], int x, int y, int size, Color color, int maxWidth) {
    char t[MESSAGE_SIZE];
    strncpy(t, text, MESSAGE_SIZE - 1);
    t[MESSAGE_SIZE - 1] = '\0';
    int len = strlen(t);
    // remove one letter each time, until the text fits
    while (len > 3 && textWidth(app, t, size) > maxWidth) {
        len--;
        t[len] = '\0';
        t[len - 1] = t[len - 2] = t[len - 3] = '.';
    }
    label(app, t, x, y, size, color);
}

// Prints a text with its middle at x
// Parameters: same as label
// Returns: nothing
void labelCenter(const App& app, const char text[], int x, int y, int size, Color color) {
    label(app, text, x - textWidth(app, text, size) / 2, y, size, color);
}

// Draws a button
// Parameters: app - the window's data, x, y, w, h - the place and size, text, color
// Returns: true if it was clicked now
bool button(const App& app, int x, int y, int w, int h, const char text[], Color color) {
    // raylib uses float numbers for places, so we change our int numbers with (float)
    Rectangle r = { (float)x, (float)y, (float)w, (float)h };
    Vector2 mouse = GetMousePosition();
    // true if the mouse is on the button. clickArea stops clicks on rows hidden under the top bar
    bool over = CheckCollisionPointRec(mouse, r) && CheckCollisionPointRec(mouse, app.clickArea);
    if (over) color = ColorBrightness(color, 0.2f);
    bool light = color.r + color.g + color.b > 420;                 // light buttons need dark text
    DrawRectangleRounded(r, 0.25f, 8, color);
    labelCenter(app, text, x + w / 2, y + (h - SMALL) / 2, SMALL, light ? BACK : TEXT);
    // true only in the frame of the click, so if (button(...)) runs its code once
    return over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Draws a text box and types in it when it is chosen
// Parameters: app - has the typed text, id - which box, x, y, w - the place, title - printed above it,
//             size - the size of the text array, hidden - true to show stars (passwords)
// Returns: nothing
void textBox(App& app, int id, int x, int y, int w, const char title[], int size, bool hidden) {
    Rectangle r = { (float)x, (float)y + 26, (float)w, 42 };
    // count the boxes on this screen, for the Tab key
    if (id >= app.boxCount) app.boxCount = id + 1;
    // a click inside chooses this box, and a click outside leaves it
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(GetMousePosition(), r)) app.focus = id;
        else if (app.focus == id) app.focus = -1;
    }

    bool typing = app.focus == id;
    int len = strlen(app.boxes[id]);
    // only the chosen box takes what is typed
    if (typing) {
        // many keys can be pressed in one frame, so take them one by one until there are none (0)
        for (int key = GetCharPressed(); key > 0; key = GetCharPressed()) {
            // 32 to 126 are the normal English letters, numbers and signs
            if (key >= 32 && key <= 126 && len < size - 1) app.boxes[id][len++] = (char)key;
        }
        // Backspace makes the text shorter, then '\0' ends it at the new place
        if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && len > 0) len--;
        app.boxes[id][len] = '\0';
    }

    char t[NAME_SIZE];                                              // the text we will show
    strcpy(t, app.boxes[id]);
    for (int i = 0; hidden && t[i] != '\0'; i++) t[i] = '*';
    int start = 0;                                                  // hide the first letters if it is too long
    while (textWidth(app, TextSubtext(t, start, len), NORMAL) > w - 30) start++;

    label(app, title, x, y, SMALL, SOFT);
    DrawRectangleRounded(r, 0.2f, 8, BACK);
    DrawRectangleRoundedLinesEx(r, 0.2f, 8, 2, typing ? ACCENT : LINES);
    label(app, TextSubtext(t, start, len), x + 12, y + 36, NORMAL, TEXT);
    if (typing) DrawRectangle(x + 14 + textWidth(app, TextSubtext(t, start, len), NORMAL), y + 35, 2, 24, ACCENT);
}

// Prints the last message in green or red
// Parameters: app - has the message, x, y - the place
// Returns: nothing
void drawMessage(const App& app, int x, int y) {
    label(app, app.message, x, y, SMALL, app.goodMessage ? GOOD : BAD);
}

// Draws the bar at the top of a screen, with the faculty logo
// Parameters: app - the window's data, title, subtitle - the two texts
// Returns: nothing
void topBar(const App& app, const char title[], const char subtitle[]) {
    DrawRectangle(0, 0, WIDTH, 84, PANEL);
    DrawRectangle(0, 84, WIDTH, 3, ACCENT);
    drawFaculty(app, 40, 11, 62);
    labelFit(app, title, 122, 8, BIG, TEXT, WIDTH - 162);
    label(app, subtitle, 122, 54, SMALL, SOFT);
}

// Starts a list that moves with the mouse wheel. Everything outside it is hidden
// Parameters: app - has the scroll, y, h - the place of the list, contentHeight - the height of all its rows
// Returns: nothing
void startList(App& app, int y, int h, int contentHeight) {
    float last = contentHeight > h ? contentHeight - h : 0;         // the most we can scroll
    // move with the wheel, but never above the first row or below the last one
    app.scroll -= GetMouseWheelMove() * 50;
    if (app.scroll > last) app.scroll = last;
    if (app.scroll < 0) app.scroll = 0;
    if (last > 0) {                                                 // the small bar on the right
        int barHeight = h * h / contentHeight;
        DrawRectangle(WIDTH - 24, y + (int)((h - barHeight) * app.scroll / last), 6, barHeight, LINES);
    }
    app.clickArea = { 0, (float)y, (float)WIDTH, (float)h };
    // draw only inside this area, and cut everything outside it
    BeginScissorMode(0, y, WIDTH - 30, h);
}

// Ends the list, so buttons work in all the window again
// Parameters: app - the window's data
// Returns: nothing
void endList(App& app) {
    EndScissorMode();
    app.clickArea = { 0, 0, (float)WIDTH, (float)HEIGHT };
}

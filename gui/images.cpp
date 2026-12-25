// images.cpp - loads and draws the posters and the logos
// The posters are named by the movie id: images/1.png is the poster of movie 1.
// To give a new movie a poster, add its image with the next number (2:3, like 400 x 600).
#include "gui.h"
using namespace std;

// Loads one image from the images folder beside the exe
// Parameters: name - the file name
// Returns: the image, or an empty one (id 0) if the file is not there
Texture2D loadImage(const char name[]) {
    Texture2D image = {};
    // TextFormat builds a text like printf: %s is a text and %d is a whole number
    const char* path = TextFormat("%simages/%s", GetApplicationDirectory(), name);
    if (!FileExists(path)) return image;
    image = LoadTexture(path);
    GenTextureMipmaps(&image);                           // keeps it smooth when it is drawn small
    SetTextureFilter(image, TEXTURE_FILTER_TRILINEAR);
    return image;
}

// Loads all the posters and the logos
// Parameters: app - gets the images
// Returns: nothing
void loadImages(App& app) {
    // movies without an image get an empty one, and drawPoster() draws a frame for them
    for (int i = 0; i < MAX_MOVIES; i++) app.posters[i] = loadImage(TextFormat("%d.png", i + 1));
    app.faculty = loadImage("faculty.png");
    app.logo = loadImage("logo.png");
    app.opening = loadImage("absolute.png");
}

// Draws the poster of a movie. If there is no poster, it draws an empty frame
// Parameters: app - has the posters, movieId - the movie, x, y - the place, w - the width (the height is 1.5 x w)
// Returns: nothing
void drawPoster(const App& app, int movieId, int x, int y, int w) {
    // posters are 2:3, so the height is 1.5 times the width
    Rectangle place = { (float)x, (float)y, (float)w, w * 1.5f };
    if (movieId < 1 || movieId > MAX_MOVIES || app.posters[movieId - 1].id == 0) {
        DrawRectangleRec(place, BACK);
        labelCenter(app, "No poster", x + w / 2, y + w * 3 / 4 - SMALL / 2, SMALL, SOFT);
    }
    else {
        Texture2D p = app.posters[movieId - 1];
        // take the full image and draw it in this place, WHITE keeps its own colors
        DrawTexturePro(p, { 0, 0, (float)p.width, (float)p.height }, place, { 0, 0 }, 0, WHITE);
    }
    DrawRectangleLinesEx(place, 1, LINES);
}

// Draws the faculty logo on a light circle, because its blue is hard to see on a dark color
// Parameters: app - has the logo, x, y - the top left corner, size - the width and height
// Returns: nothing
void drawFaculty(const App& app, int x, int y, int size) {
    Texture2D f = app.faculty;
    if (f.id == 0) return;
    DrawCircleV({ x + size / 2.0f, y + size / 2.0f }, size / 2.0f + size / 25.0f, TEXT);
    DrawTexturePro(f, { 0, 0, (float)f.width, (float)f.height }, { (float)x, (float)y, (float)size, (float)size }, { 0, 0 }, 0, WHITE);
}

#include "raylib.h"
#include <string>
using namespace std;

// ---------- Grid settings ----------
const int ROWS = 24;
const int COLS = 24;
const int NCOLORS = 9;      // color codes 0 to 8

// ---------- The picture: each number is a color code ----------
int art[ROWS][COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,7,7,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,7,7,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0},
    {0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0},
    {0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0},
    {0,0,0,0,1,2,2,1,1,1,1,1,1,1,1,1,1,2,2,1,0,0,0,0},
    {0,0,0,0,1,2,1,4,4,4,4,4,4,4,4,4,4,1,2,1,0,0,0,0},
    {0,0,0,0,1,2,1,4,4,4,5,5,5,5,4,4,4,1,2,1,0,0,0,0},
    {0,0,0,0,1,2,1,4,4,5,5,1,1,5,5,4,4,1,2,1,0,0,0,0},
    {0,0,0,0,1,2,1,4,4,5,5,1,1,5,5,4,4,1,2,1,0,0,0,0},
    {0,0,0,0,1,2,1,4,4,4,5,5,5,5,4,4,4,1,2,1,0,0,0,0},
    {0,0,0,0,1,2,1,1,4,4,4,4,4,4,4,4,1,1,2,1,0,0,0,0},
    {0,0,0,0,1,2,2,1,1,1,1,1,1,1,1,1,1,2,2,1,0,0,0,0},
    {0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0},
    {0,0,0,0,0,0,1,2,2,6,6,6,6,6,6,2,2,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,1,1,2,2,2,2,2,2,1,1,0,0,0,0,0,0,0},
    {0,0,0,0,0,1,2,1,3,3,3,3,3,3,3,3,1,2,1,0,0,0,0,0},
    {0,0,0,0,0,1,2,1,2,2,8,2,2,8,2,2,1,2,1,0,0,0,0,0},
    {0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0},
    {0,0,0,0,0,0,1,2,2,1,0,0,0,0,1,2,2,1,0,0,0,0,0,0}
};

// ---------- Color mapper: number -> color ----------
Color getColor(int code) {
    switch (code) {
        case 0: return Color{38, 52, 98, 255};     // night background
        case 1: return Color{10, 10, 16, 255};     // outline
        case 2: return Color{110, 215, 80, 255};   // alien green
        case 3: return Color{60, 150, 60, 255};    // dark green
        case 4: return Color{245, 245, 245, 255};  //  white
        case 5: return Color{250, 140, 40, 255};   // orange 
        case 6: return Color{240, 100, 150, 255};  // pink 
        case 7: return Color{255, 215, 60, 255};   // yellow 
        case 8: return Color{150, 90, 230, 255};   // purple 
        default: return WHITE;
    }
}

int main() {
    InitWindow(900, 700, "Pixel Art Gallery Card");
    SetTargetFPS(60);

    // ---------- Text stored in strings ----------
    string title = "ONE-EYED ALIEN";
    string theme = "Theme: Space Pixel Art";
    string student = "Name: Unsa Nadeem  |  Reg No: 260201045 |  Section: CS07-B";
    string cardLabel = "Card #01";
    string names[NCOLORS] = {"Night", "Outline", "Alien Green", "Dark Green", "Eye White",
                             "Orange Iris", "Pink Mouth", "Yellow Ball", "Purple Dots"};

    // ---------- Count every color by scanning the array ----------
    int counts[NCOLORS] = {0};
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            counts[art[r][c]]++;
        }
    }
    int totalCells = ROWS * COLS;
    int artPixels = totalCells - counts[0];
    int colorsUsed = 0;
    for (int i = 0; i < NCOLORS; i++) {
        if (counts[i] > 0) {
            colorsUsed++;
        }
    }

    // ---------- Card colors ----------
    Color cardColor = {15, 19, 30, 255};
    Color panelColor = {22, 28, 44, 255};
    Color borderColor = {70, 90, 125, 255};
    Color gridLineColor = {28, 40, 78, 255};
    Color cyanColor = {70, 190, 235, 255};

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        // BOX 1: outer frame
        DrawRectangle(10, 10, 880, 680, cardColor);
        DrawRectangleLines(10, 10, 880, 680, borderColor);

        // BOX 2: header
        DrawRectangle(30, 30, 840, 65, panelColor);
        DrawRectangleLines(30, 30, 840, 65, borderColor);
        DrawText(title.c_str(), 48, 40, 28, WHITE);
        DrawText(theme.c_str(), 48, 72, 16, cyanColor);

        // BOX 3: canvas
        DrawRectangle(30, 110, 500, 500, panelColor);
        DrawRectangleLines(30, 110, 500, 500, borderColor);
        DrawText("24x24 PIXEL ART CANVAS", 150, 122, 16, LIGHTGRAY);

        int cell = 18;
        int startX = 64;
        int startY = 150;
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                int x = startX + c * cell;
                int y = startY + r * cell;
                DrawRectangle(x, y, cell, cell, getColor(art[r][c]));
                DrawRectangleLines(x, y, cell, cell, gridLineColor);
            }
        }

        // BOX 4: legend and stats
        DrawRectangle(550, 110, 320, 500, panelColor);
        DrawRectangleLines(550, 110, 320, 500, borderColor);
        DrawText("COLOR LEGEND", 568, 122, 18, WHITE);
        DrawLine(568, 150, 852, 150, borderColor);

        for (int i = 0; i < NCOLORS; i++) {
            int y = 162 + i * 30;
            DrawRectangle(568, y, 20, 20, getColor(i));
            DrawRectangleLines(568, y, 20, 20, LIGHTGRAY);
            DrawText(names[i].c_str(), 600, y + 3, 16, WHITE);
            string pxText = to_string(counts[i]) + " px";
            DrawText(pxText.c_str(), 780, y + 3, 16, cyanColor);
        }

        DrawLine(568, 440, 852, 440, borderColor);
        string line1 = "Total Cells: " + to_string(totalCells);
        string line2 = "Artwork Pixels: " + to_string(artPixels);
        string line3 = "Colors Used: " + to_string(colorsUsed);
        DrawText(line1.c_str(), 568, 456, 16, LIGHTGRAY);
        DrawText(line2.c_str(), 568, 486, 16, LIGHTGRAY);
        DrawText(line3.c_str(), 568, 516, 16, LIGHTGRAY);

        // BOX 5: footer
        DrawRectangle(30, 625, 840, 45, panelColor);
        DrawRectangleLines(30, 625, 840, 45, borderColor);
        DrawText(student.c_str(), 48, 639, 16, LIGHTGRAY);
        DrawText(cardLabel.c_str(), 770, 639, 16, cyanColor);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
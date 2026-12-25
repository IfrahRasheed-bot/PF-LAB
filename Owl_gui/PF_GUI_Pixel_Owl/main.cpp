#include "raylib.h"
#include <string>
using namespace std;
Color getPixelColor(int code)
{
    switch (code)
    {
        case 0: return Color{15, 22, 40, 255};
        case 1: return Color{34, 43, 65, 255};
        case 2: return Color{126, 76, 58, 255};
        case 3: return Color{244, 226, 190, 255};
        case 4: return Color{190, 104, 69, 255};
        case 5: return Color{255, 202, 75, 255};
        case 6: return Color{235, 130, 55, 255};
        case 7: return Color{65, 190, 190, 255};
        case 8: return Color{238, 174, 65, 255};
        default: return BLACK;
    }
}
int main()
{
    const int GRID_SIZE = 24;
    const int WINDOW_WIDTH = 1200;
    const int WINDOW_HEIGHT = 820;
    const int CELL_SIZE = 19;
    int pixels[GRID_SIZE][GRID_SIZE];
    int colorCounts[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    string colorNames[9] = {
        "Deep Space", "Night Outline", "Owl Brown",
        "Warm Cream", "Wing Copper", "Golden Eyes",
        "Beak Orange", "Teal Accent", "Foot Gold"
    };
    Color palette[9] = {
        {15, 22, 40, 255},
        {34, 43, 65, 255},
        {126, 76, 58, 255},
        {244, 226, 190, 255},
        {190, 104, 69, 255},
        {255, 202, 75, 255},
        {235, 130, 55, 255},
        {65, 190, 190, 255},
        {238, 174, 65, 255}
    };
    // Start with background color (0).
    for (int y = 0; y < GRID_SIZE; y++)
    {
        for (int x = 0; x < GRID_SIZE; x++)
        {
            pixels[y][x] = 0;
        }
    }
    // Create an original pixel-art owl using coordinate conditions.
    for (int y = 0; y < GRID_SIZE; y++)
    {
        for (int x = 0; x < GRID_SIZE; x++)
        {
            // Main owl outline, including two ear tufts.
            if ((y >= 6 && y <= 19 && x >= 6 && x <= 17) ||
                (y >= 4 && y <= 7 && ((x >= 7 && x <= 9) || (x >= 14 && x <= 16))) ||
                (y >= 8 && y <= 16 && (x == 5 || x == 18)))
            {
                pixels[y][x] = 1;
            }
            // Brown body.
            if (y >= 7 && y <= 18 && x >= 7 && x <= 16)
            {
                pixels[y][x] = 2;
            }
            // Copper wings.
            if ((y >= 10 && y <= 16 && x >= 6 && x <= 8) ||
                (y >= 10 && y <= 16 && x >= 15 && x <= 17))
            {
                pixels[y][x] = 4;
            }
            // Cream belly.
            if (y >= 13 && y <= 18 && x >= 9 && x <= 14)
            {
                pixels[y][x] = 3;
            }
            // Golden eye areas.
            if ((y >= 8 && y <= 11 && x >= 8 && x <= 11) ||
                (y >= 8 && y <= 11 && x >= 12 && x <= 15))
            {
                pixels[y][x] = 5;
            }
            // Dark pupils.
            if ((y >= 9 && y <= 10 && x >= 9 && x <= 10) ||
                (y >= 9 && y <= 10 && x >= 13 && x <= 14))
            {
                pixels[y][x] = 1;
            }

            // Orange beak.
            if ((y == 12 && (x == 11 || x == 12)) ||
                (y == 13 && (x == 11 || x == 12)))
            {
                pixels[y][x] = 6;
            }

            // Teal feather accents.
            if ((y == 7 && (x == 11 || x == 12)) ||
                (y == 16 && (x == 10 || x == 13)))
            {
                pixels[y][x] = 7;
            }

            // Golden feet.
            if ((y >= 19 && y <= 20 && x >= 8 && x <= 10) ||
                (y >= 19 && y <= 20 && x >= 13 && x <= 15))
            {
                pixels[y][x] = 8;
            }
        }
    }

    // Count every color by scanning the complete 2D array.
    for (int y = 0; y < GRID_SIZE; y++)
    {
        for (int x = 0; x < GRID_SIZE; x++)
        {
            int code = pixels[y][x];
            colorCounts[code]++;
        }
    }

    int totalCells = GRID_SIZE * GRID_SIZE;
    int artworkPixels = totalCells - colorCounts[0];
    int colorsUsed = 0;

    for (int i = 1; i < 9; i++)
    {
        if (colorCounts[i] > 0)
        {
            colorsUsed++;
        }
    }

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PF GUI - Pixel Owl Gallery Card");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_S))
        {
            TakeScreenshot("output.png");
        }

        BeginDrawing();
        ClearBackground(Color{10, 15, 29, 255});

        // 1. Outer frame and margins.
        DrawRectangleLinesEx(Rectangle{18, 18, 1164, 784}, 4, Color{100, 125, 160, 255});

        // 2. Header box.
        DrawRectangle(40, 40, 1120, 105, Color{25, 35, 57, 255});
        DrawRectangleLinesEx(Rectangle{40, 40, 1120, 105}, 2, Color{90, 120, 155, 255});
        DrawText("PIXEL OWL GALLERY", 65, 58, 30, RAYWHITE);
        DrawText("Theme: Night Owl | 24 x 24 Pixel Artwork", 67, 103, 19, Color{90, 205, 210, 255});

        // 3. Left pixel-art canvas box.
        DrawRectangle(40, 165, 700, 555, Color{22, 31, 50, 255});
        DrawRectangleLinesEx(Rectangle{40, 165, 700, 555}, 2, Color{90, 120, 155, 255});
        DrawText("PIXEL ART CANVAS", 255, 180, 20, RAYWHITE);

        int startX = 162;
        int startY = 225;

        for (int y = 0; y < GRID_SIZE; y++)
        {
            for (int x = 0; x < GRID_SIZE; x++)
            {
                int code = pixels[y][x];
                DrawRectangle(startX + x * CELL_SIZE, startY + y * CELL_SIZE,
                              CELL_SIZE, CELL_SIZE, getPixelColor(code));

                DrawRectangleLines(startX + x * CELL_SIZE, startY + y * CELL_SIZE,
                                   CELL_SIZE, CELL_SIZE, Color{65, 78, 101, 255});
            }
        }

        // 4. Right color legend and statistics box.
        DrawRectangle(760, 165, 400, 555, Color{22, 31, 50, 255});
        DrawRectangleLinesEx(Rectangle{760, 165, 400, 555}, 2, Color{90, 120, 155, 255});
        DrawText("COLOR LEGEND & STATS", 785, 183, 20, RAYWHITE);
        DrawLine(785, 213, 1135, 213, Color{75, 92, 120, 255});

        for (int i = 0; i < 9; i++)
        {
            int itemY = 230 + i * 39;
            DrawRectangle(790, itemY, 23, 23, getPixelColor(i));
            DrawRectangleLines(790, itemY, 23, 23, Color{190, 200, 215, 255});
            DrawText(TextFormat("%d - %s", i, colorNames[i].c_str()), 825, itemY + 3, 16, RAYWHITE);
            DrawText(TextFormat("%d px", colorCounts[i]), 1060, itemY + 3, 16, Color{100, 210, 220, 255});
        }
        DrawLine(785, 590, 1135, 590, Color{75, 92, 120, 255});
        DrawText("LIVE ARTWORK STATISTICS", 785, 606, 17, Color{100, 210, 220, 255});
        DrawText(TextFormat("Total Grid Cells: %d", totalCells), 790, 635, 17, RAYWHITE);
        DrawText(TextFormat("Artwork Pixels: %d", artworkPixels), 790, 661, 17, RAYWHITE);
        DrawText(TextFormat("Colors Used: %d", colorsUsed), 790, 687, 17, RAYWHITE);
        // 5. Footer box with student metadata.
        DrawRectangle(40, 740, 1120, 42, Color{25, 35, 57, 255});
        DrawRectangleLinesEx(Rectangle{40, 740, 1120, 42}, 2, Color{90, 120, 155, 255});
        DrawText("Student: IFRAH RASHEED   |   Roll No: 260201062  |   Section: BSCS07-A",
                 58, 753, 16, RAYWHITE);
        DrawText("Press S to save output.png", 850, 753, 16, Color{100, 210, 220, 255});

        EndDrawing();
    }
    CloseWindow();
    return 0;
}

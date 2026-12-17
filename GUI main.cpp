#include "raylib.h"
#include <string>

using namespace std;

// ==========================================
// GRID & PALETTE CONSTANTS (Advanced Tier)
// ==========================================
const int GRID_SIZE = 24;
const int NUM_COLORS = 9;

// ==========================================
// HELPER FUNCTION: Switch-Based Color Mapper
// ==========================================
Color GetPaletteColor(int code) {
    switch (code) {
        case 0: return Color{ 16, 22, 34, 255 };    // Midnight Void (Background)
        case 1: return Color{ 255, 225, 90, 255 };  // Crescent Gold (Moon & Eyes)
        case 2: return Color{ 88, 102, 138, 255 };  // Slate Feathers (Outer Body)
        case 3: return Color{ 165, 182, 214, 255 }; // Silver Plume (Chest & Brow)
        case 4: return Color{ 235, 242, 255, 255 }; // Ivory Highlight (Face Disc)
        case 5: return Color{ 255, 140, 40, 255 };  // Amber Beak & Talons
        case 6: return Color{ 56, 210, 245, 255 };  // Cyber Cyan (Eye Pupils / Accents)
        case 7: return Color{ 115, 74, 48, 255 };   // Oak Branch
        case 8: return Color{ 52, 178, 115, 255 };  // Moss Leaf
        default: return BLACK;
    }
}

// ==========================================
// HELPER FUNCTION: Dynamic Pixel Counter
// ==========================================
void CountPixels(const int grid[GRID_SIZE][GRID_SIZE], int counts[NUM_COLORS]) {
    for (int i = 0; i < NUM_COLORS; i++) {
        counts[i] = 0;
    }
    for (int r = 0; r < GRID_SIZE; r++) {
        for (int c = 0; c < GRID_SIZE; c++) {
            int code = grid[r][c];
            if (code >= 0 && code < NUM_COLORS) {
                counts[code]++;
            }
        }
    }
}

int main() {
    // ==========================================
    // 1. METADATA & STRINGS (Edit Your Details)
    // ==========================================
    string artTitle   = "NOCTURNAL GUARDIAN OWL";
    string artTheme   = "Theme: Midnight Woodland (24x24 Color-by-Number)";
    string studentName = "Eman Fatima";       // <-- Replace with your name
    string rollNo      = "260201100";        // <-- Replace with your Roll No
    string section     = "CS-07(A)";         // <-- Replace with your Section
    string cardLabel   = "Card #01";

    string colorNames[NUM_COLORS] = {
        "0 - Midnight Void",
        "1 - Crescent Gold",
        "2 - Slate Feathers",
        "3 - Silver Plume",
        "4 - Ivory Disc",
        "5 - Amber Beak",
        "6 - Cyber Cyan",
        "7 - Oak Branch",
        "8 - Moss Leaf"
    };

    // ==========================================
    // 2. 24x24 ORIGINAL PIXEL ARTWORK ARRAY
    // ==========================================
    int artwork[GRID_SIZE][GRID_SIZE] = {
        {0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,1,0,0,0,2,2,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0},
        {0,1,1,0,0,0,2,3,2,0,0,0,0,0,0,2,3,2,0,0,0,0,0,0},
        {0,0,1,1,0,0,2,3,3,2,2,2,2,2,2,3,3,2,0,0,0,0,0,0},
        {0,0,0,1,1,0,2,2,3,3,3,3,3,3,3,3,2,2,0,0,0,0,0,0},
        {0,0,0,0,0,2,2,4,4,4,3,3,3,3,4,4,4,2,2,0,0,0,0,0},
        {0,0,0,0,0,2,4,1,1,4,4,3,3,4,4,1,1,4,2,0,0,0,0,0},
        {0,0,0,0,0,2,4,1,6,4,4,5,5,4,4,6,1,4,2,0,0,0,0,0},
        {0,0,0,0,0,2,4,4,4,4,5,5,5,5,4,4,4,4,2,0,0,0,0,0},
        {0,0,0,0,2,2,2,4,4,3,3,5,5,3,3,4,4,2,2,2,0,0,0,0},
        {0,0,0,2,2,3,2,2,3,3,4,4,4,4,3,3,2,2,3,2,2,0,0,0},
        {0,0,0,2,3,3,2,3,3,4,3,4,4,3,4,3,3,2,3,3,2,0,0,0},
        {0,0,2,2,3,2,2,3,4,3,4,4,4,4,3,4,3,2,2,3,2,2,0,0},
        {0,0,2,3,3,2,2,3,3,4,3,4,4,3,4,3,3,2,2,3,3,2,0,0},
        {0,0,2,3,2,2,2,3,3,3,4,4,4,4,3,3,3,2,2,2,3,2,0,0},
        {0,0,0,2,2,0,2,2,3,3,3,3,3,3,3,3,2,2,0,2,2,0,0,0},
        {0,0,0,0,0,0,0,2,2,3,3,3,3,3,3,2,2,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,5,5,2,2,2,2,5,5,0,0,0,8,8,0,0,0},
        {0,7,7,7,7,7,7,7,5,5,7,7,7,7,5,5,7,7,7,7,8,8,7,0},
        {7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7},
        {0,0,0,0,8,8,0,0,0,0,2,2,2,2,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,8,8,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    };

    // ==========================================
    // 3. DYNAMIC PIXEL COUNTING
    // ==========================================
    int colorCounts[NUM_COLORS];
    CountPixels(artwork, colorCounts);

    int totalCells = GRID_SIZE * GRID_SIZE;
    int artworkPixels = totalCells - colorCounts[0];

    // ==========================================
    // 4. WINDOW & 5-BOX LAYOUT GEOMETRY
    // ==========================================
    const int screenW = 1040;
    const int screenH = 820;
    InitWindow(screenW, screenH, "PF GUI Assignment - Pixel Art Gallery Card");
    SetTargetFPS(60);

    // Palette for UI Chrome
    Color bgWindow     = Color{ 13, 18, 28, 255 };
    Color boxFill      = Color{ 19, 26, 40, 255 };
    Color borderCol    = Color{ 68, 92, 130, 255 };
    Color gridLineCol  = Color{ 38, 50, 72, 255 };
    Color textPrimary  = Color{ 240, 244, 252, 255 };
    Color textAccent   = Color{ 56, 210, 245, 255 };
    Color textMuted    = Color{ 160, 175, 200, 255 };

    // Box 1: Outer Frame Margins
    int outerPad = 18;
    int innerPad = 16;

    // Box 2: Header Box
    int headerX = outerPad + innerPad;
    int headerY = outerPad + innerPad;
    int headerW = screenW - 2 * (outerPad + innerPad);
    int headerH = 86;

    // Box 5: Footer Box
    int footerH = 54;
    int footerX = headerX;
    int footerY = screenH - outerPad - innerPad - footerH;
    int footerW = headerW;

    // Middle Row (Box 3 Left + Box 4 Right)
    int midY = headerY + headerH + innerPad;
    int midH = footerY - midY - innerPad;

    // Box 3: Pixel Art Canvas Box (Left)
    int canvasBoxX = headerX;
    int canvasBoxY = midY;
    int canvasBoxW = 580;
    int canvasBoxH = midH;

    // Box 4: Color Legend & Stats Box (Right)
    int legendBoxX = canvasBoxX + canvasBoxW + innerPad;
    int legendBoxY = midY;
    int legendBoxW = headerW - canvasBoxW - innerPad;
    int legendBoxH = midH;

    // Grid Cell Dimensions inside Box 3
    int cellSize = 21;
    int gridPixelW = GRID_SIZE * cellSize;
    int gridPixelH = GRID_SIZE * cellSize;
    int gridStartX = canvasBoxX + (canvasBoxW - gridPixelW) / 2;
    int gridStartY = canvasBoxY + 46;

    // ==========================================
    // 5. MAIN RENDER LOOP
    // ==========================================
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(bgWindow);

        // --- BOX 1: Outer Frame ---
        DrawRectangleLinesEx(
            Rectangle{ (float)outerPad, (float)outerPad, (float)(screenW - 2 * outerPad), (float)(screenH - 2 * outerPad) },
            2.0f, borderCol
        );

        // --- BOX 2: Header Box ---
        DrawRectangle(headerX, headerY, headerW, headerH, boxFill);
        DrawRectangleLinesEx(Rectangle{ (float)headerX, (float)headerY, (float)headerW, (float)headerH }, 1.5f, borderCol);
        DrawText(artTitle.c_str(), headerX + 20, headerY + 16, 28, textPrimary);
        DrawText(artTheme.c_str(), headerX + 20, headerY + 52, 18, textAccent);

        // --- BOX 3: Pixel Art Canvas Box ---
        DrawRectangle(canvasBoxX, canvasBoxY, canvasBoxW, canvasBoxH, boxFill);
        DrawRectangleLinesEx(Rectangle{ (float)canvasBoxX, (float)canvasBoxY, (float)canvasBoxW, (float)canvasBoxH }, 1.5f, borderCol);

        string canvasTitle = "24x24 PIXEL ART CANVAS";
        int titleW = MeasureText(canvasTitle.c_str(), 18);
        DrawText(canvasTitle.c_str(), canvasBoxX + (canvasBoxW - titleW) / 2, canvasBoxY + 16, 18, textMuted);

        // Render 24x24 Grid via Nested Loops
        for (int r = 0; r < GRID_SIZE; r++) {
            for (int c = 0; c < GRID_SIZE; c++) {
                int px = gridStartX + c * cellSize;
                int py = gridStartY + r * cellSize;
                Color cellColor = GetPaletteColor(artwork[r][c]);

                DrawRectangle(px, py, cellSize, cellSize, cellColor);
                DrawRectangleLines(px, py, cellSize, cellSize, gridLineCol);
            }
        }
        // Crisp outer border around the 24x24 grid
        DrawRectangleLinesEx(Rectangle{ (float)gridStartX, (float)gridStartY, (float)gridPixelW, (float)gridPixelH }, 2.0f, borderCol);

        // --- BOX 4: Color Legend & Stats Box ---
        DrawRectangle(legendBoxX, legendBoxY, legendBoxW, legendBoxH, boxFill);
        DrawRectangleLinesEx(Rectangle{ (float)legendBoxX, (float)legendBoxY, (float)legendBoxW, (float)legendBoxH }, 1.5f, borderCol);

        int lx = legendBoxX + 22;
        int ly = legendBoxY + 18;
        DrawText("COLOR LEGEND", lx, ly, 20, textPrimary);

        // Loop-render 9 Color Swatches, Names, and Dynamic Pixel Counts
        int rowStartY = ly + 42;
        int rowStepY  = 40;
        for (int i = 0; i < NUM_COLORS; i++) {
            int itemY = rowStartY + i * rowStepY;

            // Color Swatch
            DrawRectangle(lx, itemY, 24, 24, GetPaletteColor(i));
            DrawRectangleLines(lx, itemY, 24, 24, textPrimary);

            // Color Label
            DrawText(colorNames[i].c_str(), lx + 36, itemY + 3, 17, textPrimary);

            // Right-aligned Pixel Count
            string countStr = to_string(colorCounts[i]) + " px";
            int countW = MeasureText(countStr.c_str(), 17);
            DrawText(countStr.c_str(), legendBoxX + legendBoxW - 22 - countW, itemY + 3, 17, textAccent);
        }

        // Divider Line above Summary Stats
        int divY = rowStartY + NUM_COLORS * rowStepY + 12;
        DrawLine(lx, divY, legendBoxX + legendBoxW - 22, divY, borderCol);

        // Summary Statistics
        int statsY = divY + 18;
        string totalStr   = "Total Grid Cells: " + to_string(totalCells);
        string artPxStr   = "Artwork Pixels (1-8): " + to_string(artworkPixels);
        string colorsStr  = "Colors Used: " + to_string(NUM_COLORS) + " (Codes 0-8)";

        DrawText(totalStr.c_str(), lx, statsY, 17, textMuted);
        DrawText(artPxStr.c_str(), lx, statsY + 30, 17, textMuted);
        DrawText(colorsStr.c_str(), lx, statsY + 60, 17, textMuted);

        // --- BOX 5: Footer Box ---
        DrawRectangle(footerX, footerY, footerW, footerH, boxFill);
        DrawRectangleLinesEx(Rectangle{ (float)footerX, (float)footerY, (float)footerW, (float)footerH }, 1.5f, borderCol);

        string footerLeft = "Student: Eman Fatima   |   Roll No: 260201100   |   Section: CS-07(A)";
        DrawText(footerLeft.c_str(), footerX + 20, footerY + 18, 17, textPrimary);

        int cardW = MeasureText(cardLabel.c_str(), 17);
        DrawText(cardLabel.c_str(), footerX + footerW - 20 - cardW, footerY + 18, 17, textAccent);

        EndDrawing();
if (IsKeyPressed(KEY_S)) TakeScreenshot("output.png");

    }

    CloseWindow();
    return 0;
}

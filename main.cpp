#include "raylib.h"
#include <chrono>
#include <string>
#include <vector>
#include <cstring> // Required for strlen

// Helper to convert C++20 weekday to string using c_encoding()
std::string getWeekdayName(std::chrono::weekday wd) {
    std::vector<std::string> days = {
        "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
    };
    return days[wd.c_encoding()];
}

int main() {
    // Initialize Window
    const int screenWidth = 600;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Day of the Week Calculator - Raylib GUI");
    SetTargetFPS(60);

    // Input buffers (strings to hold text typing)
    char yearChars[10] = "";
    char monthChars[5] = "";
    char dayChars[5] = "";

    int activeTextBox = -1; // 0 = year, 1 = month, 2 = day, -1 = none

    std::string resultText = "Enter a date and click Calculate.";
    Color resultColor = DARKGRAY;

    while (!WindowShouldClose()) {
        // --- 1. UPDATE LOGIC ---
        Vector2 mousePos = GetMousePosition();

        // Define bounding boxes for inputs and buttons
        Rectangle yearBox = { 250, 100, 120, 40 };
        Rectangle monthBox = { 250, 160, 120, 40 };
        Rectangle dayBox = { 250, 220, 120, 40 };

        // Two side-by-side buttons
        Rectangle calcButton = { 100, 290, 180, 45 };
        Rectangle clearButton = { 310, 290, 180, 45 };

        // Handle mouse clicks to switch active text boxes
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mousePos, yearBox)) activeTextBox = 0;
            else if (CheckCollisionPointRec(mousePos, monthBox)) activeTextBox = 1;
            else if (CheckCollisionPointRec(mousePos, dayBox)) activeTextBox = 2;
            else activeTextBox = -1;
        }

        // Handle typing if a text box is active
        if (activeTextBox != -1) {
            int key = GetCharPressed();
            while (key > 0) {
                // Allow only numbers
                if (key >= '0' && key <= '9') {
                    if (activeTextBox == 0 && strlen(yearChars) < 8) {
                        int len = (int)strlen(yearChars);
                        yearChars[len] = (char)key;
                        yearChars[len + 1] = '\0';
                    } else if (activeTextBox == 1 && strlen(monthChars) < 2) {
                        int len = (int)strlen(monthChars);
                        monthChars[len] = (char)key;
                        monthChars[len + 1] = '\0';
                    } else if (activeTextBox == 2 && strlen(dayChars) < 2) {
                        int len = (int)strlen(dayChars);
                        dayChars[len] = (char)key;
                        dayChars[len + 1] = '\0';
                    }
                }
                key = GetCharPressed();
            }

            // Handle backspace
            if (IsKeyPressed(KEY_BACKSPACE)) {
                if (activeTextBox == 0) {
                    int len = (int)strlen(yearChars);
                    if (len > 0) yearChars[len - 1] = '\0';
                } else if (activeTextBox == 1) {
                    int len = (int)strlen(monthChars);
                    if (len > 0) monthChars[len - 1] = '\0';
                } else if (activeTextBox == 2) {
                    int len = (int)strlen(dayChars);
                    if (len > 0) dayChars[len - 1] = '\0';
                }
            }
        }

        // Handle Clear Button click
        bool clearPressed = CheckCollisionPointRec(mousePos, clearButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        if (clearPressed || IsKeyPressed(KEY_ESCAPE)) {
            yearChars[0] = '\0';
            monthChars[0] = '\0';
            dayChars[0] = '\0';
            activeTextBox = -1;
            resultText = "Enter a date and click Calculate.";
            resultColor = DARKGRAY;
        }

        // Handle calculation on button click or Enter key
        bool calculatePressed = CheckCollisionPointRec(mousePos, calcButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        if (calculatePressed || IsKeyPressed(KEY_ENTER)) {
            try {
                // Check if fields are empty
                if (strlen(yearChars) == 0 || strlen(monthChars) == 0 || strlen(dayChars) == 0) {
                    resultText = "Please fill in all fields!";
                    resultColor = RED;
                } else {
                    int yVal = std::stoi(yearChars);
                    int mVal = std::stoi(monthChars);
                    int dVal = std::stoi(dayChars);

                    std::chrono::year y{yVal};
                    std::chrono::month m{static_cast<unsigned>(mVal)};
                    std::chrono::day d{static_cast<unsigned>(dVal)};
                    std::chrono::year_month_day ymd{y, m, d};

                    if (!ymd.ok()) {
                        resultText = "Invalid calendar date!";
                        resultColor = RED;
                    } else {
                        std::chrono::weekday wd{ymd};
                        resultText = "Falls on a: " + getWeekdayName(wd);
                        resultColor = DARKGREEN;
                    }
                }
            } catch (...) {
                resultText = "Please fill in valid numbers!";
                resultColor = RED;
            }
        }

        // --- 2. DRAWING ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Title
        DrawText("Day of the Week Calculator", 115, 30, 24, DARKBLUE);

        // Labels
        DrawText("Year:", 170, 110, 20, DARKGRAY);
        DrawText("Month (1-12):", 100, 170, 20, DARKGRAY);
        DrawText("Day (1-31):", 125, 230, 20, DARKGRAY);

        // Draw Year Text Box
        DrawRectangleRec(yearBox, LIGHTGRAY);
        if (activeTextBox == 0) DrawRectangleLines((int)yearBox.x, (int)yearBox.y, (int)yearBox.width, (int)yearBox.height, BLUE);
        DrawText(yearChars, (int)yearBox.x + 10, (int)yearBox.y + 10, 20, BLACK);

        // Draw Month Text Box
        DrawRectangleRec(monthBox, LIGHTGRAY);
        if (activeTextBox == 1) DrawRectangleLines((int)monthBox.x, (int)monthBox.y, (int)monthBox.width, (int)monthBox.height, BLUE);
        DrawText(monthChars, (int)monthBox.x + 10, (int)monthBox.y + 10, 20, BLACK);

        // Draw Day Text Box
        DrawRectangleRec(dayBox, LIGHTGRAY);
        if (activeTextBox == 2) DrawRectangleLines((int)dayBox.x, (int)dayBox.y, (int)dayBox.width, (int)dayBox.height, BLUE);
        DrawText(dayChars, (int)dayBox.x + 10, (int)dayBox.y + 10, 20, BLACK);

        // Draw Calculate Button
        bool hoverCalc = CheckCollisionPointRec(mousePos, calcButton);
        DrawRectangleRec(calcButton, hoverCalc ? BLUE : DARKBLUE);
        DrawText("Calculate", (int)calcButton.x + 45, (int)calcButton.y + 12, 20, WHITE);

        // Draw Clear Button
        bool hoverClear = CheckCollisionPointRec(mousePos, clearButton);
        DrawRectangleRec(clearButton, hoverClear ? LIGHTGRAY : GRAY);
        DrawText("Clear", (int)clearButton.x + 65, (int)clearButton.y + 12, 20, WHITE);

        // Draw Result Text (centered dynamically)
        int textWidth = MeasureText(resultText.c_str(), 22);
        DrawText(resultText.c_str(), (screenWidth - textWidth) / 2, 370, 22, resultColor);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
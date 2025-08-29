#include <iostream>
#include <vector>
#include <raylib.h>
#include "Game.h"
#include "ChildBlocks.cpp"
using namespace std;

double UpdateTime = 0;
bool eventTriggered(double time)
{
    double CurrentTime = GetTime();
    if (CurrentTime - UpdateTime >= time)
    {
        UpdateTime = CurrentTime;
        return true;
    }
    return false;
}


void DrawBackgroundGradient(int width, int height, Color top, Color bottom)
{
    for (int y = 0; y < height; y++)
    {
        float t = (float)y / height;
        Color color = {
            (unsigned char)(top.r + t * (bottom.r - top.r)),
            (unsigned char)(top.g + t * (bottom.g - top.g)),
            (unsigned char)(top.b + t * (bottom.b - top.b)),
            255 };
        DrawLine(0, y, width, y, color);
    }
}

int main()
{
    InitWindow(500, 700, "TETRIS!");
    SetTargetFPS(120);

    // Theme colors
    Color neonBlue = { 0, 200, 255, 255 };
    Color neonGreen = { 50, 255, 100, 255 };
    Color bgTop = { 15, 15, 40, 255 };
    Color bgBottom = { 0, 0, 0, 255 };

    Font font = LoadFontEx("F:/vs project/tetris/fonts", 64, 0, 0);

    Game game = Game();

    while (!WindowShouldClose())
    {
        BeginDrawing();

        
        DrawBackgroundGradient(500, 620, bgTop, bgBottom);

        
        const char* title = "TETRIS";
        Vector2 titleSize = MeasureTextEx(font, title, 60, 4);
        Vector2 titlePos = { (500 - titleSize.x) / 2, 10 };

        for (int i = 0; i < 8; i++)
        {
            DrawTextEx(font, title,
                { titlePos.x - i, titlePos.y - i },
                60, 4, Fade(neonBlue, 0.1f));
        }
        DrawTextEx(font, title, titlePos, 60, 4, neonBlue);

        // Game logic
        if (!game.GameOver)
        {
            game.Input();
            if (eventTriggered(0.2))
            {
                game.moveDown();
            }
        }
        game.Draw();

        
        DrawTextEx(font, "SCORE", { 385, 80 }, 25, 2, neonGreen);
        DrawRectangleRounded({ 340, 110, 150, 60 }, 0.3, 6, Fade(WHITE, 0.25f));
        DrawRectangleRoundedLines({ 340, 110, 150, 60 }, 0.3, 6, 2, neonGreen);

        // Score display
        char ScoreText[10];
        sprintf_s(ScoreText, "%d", game.Score);
        Vector2 textSize = MeasureTextEx(font, ScoreText, 30, 2);
        DrawTextEx(font, ScoreText,
            { 340 + (150 - textSize.x) / 2, 125 },
            30, 2, WHITE);

        // Next Block panel
        DrawTextEx(font, "NEXT", { 395, 200 }, 25, 2, neonGreen);
        DrawRectangleRoundedLines({ 340, 230, 150, 130 }, 0.3, 6, 2, neonBlue);

        if (game.GameOver)
        {
            float scale = 40 + 5 * sin(GetTime() * 5);
            Vector2 goSize = MeasureTextEx(font, "GAME OVER", scale, 2);
            DrawTextEx(font, "GAME OVER",
                { (500 - goSize.x) / 2, 400 },
                scale, 2, RED);

            
            Rectangle restartBtn = { 180, 500, 140, 50 };
            Color btnColor = CheckCollisionPointRec(GetMousePosition(), restartBtn) ? neonGreen : Fade(neonGreen, 0.6f);

            DrawRectangleRounded(restartBtn, 0.3, 6, btnColor);
            DrawRectangleRoundedLines(restartBtn, 0.3, 6, 2, WHITE);

            Vector2 txtSize = MeasureTextEx(font, "RESTART", 25, 2);
            DrawTextEx(font, "RESTART",
                { restartBtn.x + (restartBtn.width - txtSize.x) / 2,
                  restartBtn.y + (restartBtn.height - txtSize.y) / 2 },
                25, 2, BLACK);

            
            if (CheckCollisionPointRec(GetMousePosition(), restartBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                game = Game();
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

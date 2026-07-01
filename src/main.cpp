#include <raylib.h>
#include "game.hpp"
#include <string>

std::string FormatWithLeadingZeros(int number, int width) {
    std::string numberText = std::to_string(number);
    int leadingZeros = width - numberText.length();
    if(leadingZeros < 0) {
        leadingZeros = 0;
    }
    return numberText = std::string(leadingZeros, '0') + numberText;
}

void DrawCenteredText(Font font, const char* text, float y, float fontSize, Color color)
{
    Vector2 size = MeasureTextEx(font, text, fontSize, 2);
    DrawTextEx(font, text, {(GetScreenWidth() - size.x) / 2.0f, y}, fontSize, 2, color);
}

int main()
{
    Color grey = {29, 29, 27, 255};
    Color yellow = {243, 216, 63, 255};
    int offset = 50;
    int windowWidth = 750;
    int windowHeight = 700;

    InitWindow(windowWidth + offset, windowHeight + 2 * offset, "C++ Space Invaders");
    SetExitKey(KEY_NULL);
    InitAudioDevice();

    Font font = LoadFontEx("Font/monogram.ttf", 64, 0, 0);
    Texture2D spaceshipImage = LoadTexture("Graphics/spaceship.png");

    SetTargetFPS(60);

    Game game;

    while(WindowShouldClose() == false) {
        UpdateMusicStream(game.music);
        game.HandleInput();
        game.Update();
        BeginDrawing();
        ClearBackground(grey);
        DrawRectangleRoundedLinesEx({10, 10, 780, 780}, 0.18f, 20, 2, yellow); //DrawRectangleRoundedLinesEx Added in raylib 5.5
        //DrawRectangleRoundedLines({10, 10, 780, 780}, 0.18f, 20, 2, yellow); //Use this for previous raylib versions
        DrawLineEx({25, 730}, {775, 730}, 3, yellow);

        DrawTextEx(font, "SCORE", {50, 15}, 34, 2, yellow);
        std::string scoreText = FormatWithLeadingZeros(game.score, 5);
        DrawTextEx(font, scoreText.c_str(), {50, 40}, 34, 2, yellow);

        DrawTextEx(font, "HIGH-SCORE", {570, 15}, 34, 2, yellow);
        std::string highscoreText = FormatWithLeadingZeros(game.highscore, 5);
        DrawTextEx(font, highscoreText.c_str(), {655, 40}, 34, 2, yellow);

        game.Draw();

        if(game.state == GameState::MainMenu) {
            DrawCenteredText(font, "SPACE INVADERS", 185, 64, yellow);
            DrawCenteredText(font, "SELECT DIFFICULTY", 310, 34, yellow);
            std::string difficultyText = "< " + game.GetDifficultyName() + " >";
            DrawCenteredText(font, difficultyText.c_str(), 355, 44, WHITE);
            DrawCenteredText(font, "LEFT / RIGHT TO CHANGE", 440, 28, yellow);
            DrawCenteredText(font, "ENTER TO START", 480, 34, yellow);
        } else {
            std::string difficultyText = "MODE " + game.GetDifficultyName();
            DrawTextEx(font, difficultyText.c_str(), {540, 740}, 30, 2, yellow);

            float x = 50.0;
            for(int i = 0; i < game.lives; i ++) {
                DrawTextureV(spaceshipImage, {x, 745}, WHITE);
                x += 50;
            }
        }

        if(game.state == GameState::Paused) {
            DrawRectangle(25, 25, 750, 705, {0, 0, 0, 170});
            DrawCenteredText(font, "PAUSED", 305, 64, yellow);
            DrawCenteredText(font, "P OR ESC TO RESUME", 395, 32, WHITE);
            DrawCenteredText(font, "M FOR MAIN MENU", 435, 32, WHITE);
        }

        if(game.state == GameState::GameOver) {
            DrawRectangle(25, 25, 750, 705, {0, 0, 0, 170});
            DrawCenteredText(font, "GAME OVER", 275, 64, yellow);
            DrawCenteredText(font, "ENTER TO PLAY AGAIN", 380, 34, WHITE);
            DrawCenteredText(font, "M FOR MAIN MENU", 425, 32, WHITE);
        }

        EndDrawing();
    }

    UnloadTexture(spaceshipImage);
    UnloadFont(font);
    CloseWindow();
    CloseAudioDevice();
}

#include "game.hpp"
#include <iostream>
#include <fstream>

Game::Game()
{
    music = LoadMusicStream("Sounds/music.ogg");
    explosionSound = LoadSound("Sounds/explosion.ogg");
    PlayMusicStream(music);
    difficulty = Difficulty::Normal;
    state = GameState::MainMenu;
    run = false;
    lives = 0;
    score = 0;
    highscore = loadHighscoreFromFile();
    aliensDirection = 1;
    alienMoveStep = 1;
    alienLaserSpeed = 6;
    alienLaserShootInterval = 0.35f;
    timeLastAlienFired = 0.0f;
    timeLastSpawn = 0.0f;
    mysteryShipSpawnInterval = GetRandomValue(10, 20);
}

Game::~Game() {
    Alien::UnloadImages();
    UnloadMusicStream(music);
    UnloadSound(explosionSound);
}

void Game::Update() {
    UpdateExplosions();

    if(state == GameState::Playing) {

        double currentTime = GetTime();
        if(currentTime - timeLastSpawn > mysteryShipSpawnInterval) {
            mysteryship.Spawn();
            timeLastSpawn = GetTime();
            mysteryShipSpawnInterval = GetRandomValue(10, 20);
        }

        for(auto& laser: spaceship.lasers) {
            laser.Update();
        }

        MoveAliens();

        AlienShootLaser();

        for(auto& laser: alienLasers) {
            laser.Update();
        }

        DeleteInactiveLasers();
        
        mysteryship.Update();

        CheckForCollisions();
    }
}

void Game::Draw() {
    if(state == GameState::MainMenu) {
        return;
    }

    if(state == GameState::Playing || state == GameState::Paused || state == GameState::GameOver) {
        spaceship.Draw();
    }

    for(auto& laser: spaceship.lasers) {
        laser.Draw();
    }

    for(auto& obstacle: obstacles) {
        obstacle.Draw();
    }

    for(auto& alien: aliens) {
        alien.Draw();
    }

    for(auto& laser: alienLasers) {
        laser.Draw();
    }

    mysteryship.Draw();
    DrawExplosions();
}

void Game::HandleInput() {
    if(state == GameState::MainMenu) {
        if(IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
            SelectPreviousDifficulty();
        }
        if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
            SelectNextDifficulty();
        }
        if(IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            StartGame();
        }
        return;
    }

    if(state == GameState::GameOver) {
        if(IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            StartGame();
        }
        if(IsKeyPressed(KEY_M)) {
            Reset();
            state = GameState::MainMenu;
            run = false;
        }
        return;
    }

    if(IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
        if(state == GameState::Playing) {
            state = GameState::Paused;
            run = false;
        } else if(state == GameState::Paused) {
            state = GameState::Playing;
            run = true;
        }
        return;
    }

    if(state == GameState::Paused) {
        if(IsKeyPressed(KEY_M)) {
            Reset();
            state = GameState::MainMenu;
            run = false;
        }
        return;
    }

    if(state == GameState::Playing){
        if(IsKeyDown(KEY_LEFT)) {
            spaceship.MoveLeft();
        } else if (IsKeyDown(KEY_RIGHT)){
            spaceship.MoveRight();
        } else if (IsKeyDown(KEY_SPACE)) {
            spaceship.FireLaser();
        }
    }
}

void Game::DeleteInactiveLasers()
{
    for(auto it = spaceship.lasers.begin(); it != spaceship.lasers.end();){
        if(!it -> active) {
            it = spaceship.lasers.erase(it);
        } else {
            ++ it;
        }
    }

    for(auto it = alienLasers.begin(); it != alienLasers.end();){
        if(!it -> active) {
            it = alienLasers.erase(it);
        } else {
            ++ it;
        }
    }
}

std::vector<Obstacle> Game::CreateObstacles()
{
    int obstacleWidth = Obstacle::grid[0].size() * 3;
    float gap = (GetScreenWidth() - (4 * obstacleWidth))/5;

    for(int i = 0; i < 4; i++) {
        float offsetX = (i + 1) * gap + i * obstacleWidth;
        obstacles.push_back(Obstacle({offsetX, float(GetScreenHeight() - 200)}));
    }
    return obstacles;
}

std::vector<Alien> Game::CreateAliens()
{
    std::vector<Alien> aliens;
    for(int row = 0; row < 5; row++) {
        for(int column = 0; column < 11; column++) {

            int alienType;
            if(row == 0) {
                alienType = 3;
            } else if (row == 1 || row == 2) {
                alienType = 2;
            } else {
                alienType = 1;
            }

            float x = 75 + column * 55;
            float y = 110 + row * 55;
            aliens.push_back(Alien(alienType, {x, y}));
        }
    }
    return aliens;
}

void Game::MoveAliens() {
    for(auto& alien: aliens) {
        if(alien.position.x + alien.alienImages[alien.type - 1].width > GetScreenWidth() - 25) {
            aliensDirection = -1;
            MoveDownAliens(4);
        }
        if(alien.position.x < 25) {
            aliensDirection = 1;
            MoveDownAliens(4);
        }

        alien.Update(aliensDirection * alienMoveStep);
    }
}

void Game::MoveDownAliens(int distance)
{
    for(auto& alien: aliens) {
        alien.position.y += distance;
    }
}

void Game::AlienShootLaser()
{
    double currentTime = GetTime();
    if(currentTime - timeLastAlienFired >= alienLaserShootInterval && !aliens.empty()) {
        int randomIndex = GetRandomValue(0, aliens.size() - 1);
        Alien& alien = aliens[randomIndex];
        alienLasers.push_back(Laser({alien.position.x + alien.alienImages[alien.type -1].width/2, 
                                    alien.position.y + alien.alienImages[alien.type - 1].height}, alienLaserSpeed));
        timeLastAlienFired = GetTime();
    }
}

void Game::CheckForCollisions()
{
    //Spaceship Lasers

    for(auto& laser: spaceship.lasers) {
        auto it = aliens.begin();
        while(it != aliens.end()){
            if(CheckCollisionRecs(it -> getRect(), laser.getRect()))
            {
                Rectangle alienRect = it -> getRect();
                PlaySound(explosionSound);
                if(it -> type == 1) {
                    score += 100;
                } else if (it -> type == 2) {
                    score += 200;
                } else if(it -> type == 3) {
                    score += 300;
                }
                checkForHighscore();
                AddExplosion({alienRect.x + alienRect.width / 2, alienRect.y + alienRect.height / 2}, {243, 216, 63, 255});

                it = aliens.erase(it);
                laser.active = false;
            } else {
                ++it;
            }
        }

        for(auto& obstacle: obstacles){
            auto it = obstacle.blocks.begin();
            while(it != obstacle.blocks.end()){
                if(CheckCollisionRecs(it -> getRect(), laser.getRect())){
                    it = obstacle.blocks.erase(it);
                    laser.active = false;
                } else {
                    ++it;
                }
            }
        }

        if(CheckCollisionRecs(mysteryship.getRect(), laser.getRect())){
            Rectangle mysteryRect = mysteryship.getRect();
            mysteryship.alive = false;
            laser.active = false;
            score += 500;
            checkForHighscore();
            PlaySound(explosionSound);
            AddExplosion({mysteryRect.x + mysteryRect.width / 2, mysteryRect.y + mysteryRect.height / 2}, {255, 80, 80, 255});
        }
    }

    //Alien Lasers

    for(auto& laser: alienLasers) {
        if(CheckCollisionRecs(laser.getRect(), spaceship.getRect())){
            Rectangle shipRect = spaceship.getRect();
            laser.active = false;
            lives --;
            PlaySound(explosionSound);
            AddExplosion({shipRect.x + shipRect.width / 2, shipRect.y + shipRect.height / 2}, {80, 190, 255, 255});
            if(lives == 0) {
                GameOver();
            }
        }

          for(auto& obstacle: obstacles){
            auto it = obstacle.blocks.begin();
            while(it != obstacle.blocks.end()){
                if(CheckCollisionRecs(it -> getRect(), laser.getRect())){
                    it = obstacle.blocks.erase(it);
                    laser.active = false;
                } else {
                    ++it;
                }
            }
        }
    }

    //Alien Collision with Obstacle
    
    for(auto& alien: aliens) {
        for(auto& obstacle: obstacles) {
            auto it = obstacle.blocks.begin();
            while(it != obstacle.blocks.end()) {
                if(CheckCollisionRecs(it -> getRect(), alien.getRect())) {
                    it = obstacle.blocks.erase(it);
                } else {
                    it ++;
                }
            }
        }

        if(CheckCollisionRecs(alien.getRect(), spaceship.getRect())) {
            Rectangle shipRect = spaceship.getRect();
            AddExplosion({shipRect.x + shipRect.width / 2, shipRect.y + shipRect.height / 2}, {80, 190, 255, 255});
            GameOver();
        }
    }

    if(aliens.empty() && state == GameState::Playing) {
        StartNextWave();
    }
}

void Game::GameOver()
{
    run = false;
    state = GameState::GameOver;
    checkForHighscore();
}

void Game::InitGame()
{
    obstacles = CreateObstacles();
    aliens = CreateAliens();
    aliensDirection = 1;
    timeLastAlienFired = 0.0;
    timeLastSpawn = 0.0;
    ApplyDifficulty();
    score = 0;
    highscore = loadHighscoreFromFile();
    run = true;
    state = GameState::Playing;
    mysteryShipSpawnInterval = GetRandomValue(10, 20);
}

void Game::StartGame()
{
    Reset();
    InitGame();
}

std::string Game::GetDifficultyName() const
{
    if(difficulty == Difficulty::Easy) {
        return "EASY";
    }
    if(difficulty == Difficulty::Hard) {
        return "HARD";
    }
    return "NORMAL";
}

std::string Game::GetStateText() const
{
    if(state == GameState::MainMenu) {
        return "MAIN MENU";
    }
    if(state == GameState::Paused) {
        return "PAUSED";
    }
    if(state == GameState::GameOver) {
        return "GAME OVER";
    }
    return "PLAYING";
}

void Game::ApplyDifficulty()
{
    if(difficulty == Difficulty::Easy) {
        lives = 5;
        alienMoveStep = 1;
        alienLaserSpeed = 5;
        alienLaserShootInterval = 0.65f;
    } else if(difficulty == Difficulty::Hard) {
        lives = 2;
        alienMoveStep = 2;
        alienLaserSpeed = 8;
        alienLaserShootInterval = 0.22f;
    } else {
        lives = 3;
        alienMoveStep = 1;
        alienLaserSpeed = 6;
        alienLaserShootInterval = 0.35f;
    }
}

void Game::SelectNextDifficulty()
{
    if(difficulty == Difficulty::Easy) {
        difficulty = Difficulty::Normal;
    } else if(difficulty == Difficulty::Normal) {
        difficulty = Difficulty::Hard;
    } else {
        difficulty = Difficulty::Easy;
    }
}

void Game::SelectPreviousDifficulty()
{
    if(difficulty == Difficulty::Easy) {
        difficulty = Difficulty::Hard;
    } else if(difficulty == Difficulty::Normal) {
        difficulty = Difficulty::Easy;
    } else {
        difficulty = Difficulty::Normal;
    }
}

void Game::StartNextWave()
{
    score += 1000;
    checkForHighscore();
    aliens = CreateAliens();
    alienLasers.clear();
    spaceship.lasers.clear();
    aliensDirection = 1;
    timeLastAlienFired = GetTime();
}

void Game::AddExplosion(Vector2 position, Color color)
{
    explosions.push_back({position, 0.0f, 0.45f, color});
}

void Game::UpdateExplosions()
{
    float frameTime = GetFrameTime();
    for(auto it = explosions.begin(); it != explosions.end();) {
        it -> age += frameTime;
        if(it -> age >= it -> duration) {
            it = explosions.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::DrawExplosions()
{
    for(auto& explosion: explosions) {
        float progress = explosion.age / explosion.duration;
        float radius = 8.0f + progress * 24.0f;
        Color fadingColor = explosion.color;
        fadingColor.a = static_cast<unsigned char>((1.0f - progress) * 255);

        DrawCircleLines(static_cast<int>(explosion.position.x), static_cast<int>(explosion.position.y), radius, fadingColor);
        DrawCircleV(explosion.position, 4.0f + progress * 8.0f, fadingColor);
        DrawLineEx({explosion.position.x - radius, explosion.position.y}, {explosion.position.x + radius, explosion.position.y}, 2, fadingColor);
        DrawLineEx({explosion.position.x, explosion.position.y - radius}, {explosion.position.x, explosion.position.y + radius}, 2, fadingColor);
    }
}

void Game::checkForHighscore()
{
    if(score > highscore) {
        highscore = score;
        saveHighscoreToFile(highscore);
    }
}

void Game::saveHighscoreToFile(int highscore)
{
    std::ofstream highscoreFile("highscore.txt");
    if(highscoreFile.is_open()) {
        highscoreFile << highscore;
        highscoreFile.close();
    } else {
        std::cerr << "Failed to save highscore to file" << std::endl;
    }
}

int Game::loadHighscoreFromFile() {
    int loadedHighscore = 0;
    std::ifstream highscoreFile("highscore.txt");
    if(highscoreFile.is_open()) {
        highscoreFile >> loadedHighscore;
        highscoreFile.close();
    } else {
        std::cerr << "Failed to load highscore from file." << std::endl;
    }
    return loadedHighscore;
}

void Game::Reset() {
    spaceship.Reset();
    aliens.clear();
    alienLasers.clear();
    obstacles.clear();
    explosions.clear();
    mysteryship.alive = false;
}

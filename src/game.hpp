#pragma once
#include "spaceship.hpp"
#include "obstacle.hpp"
#include "alien.hpp"
#include "mysteryship.hpp"
#include <string>

enum class GameState {
    MainMenu,
    Playing,
    Paused,
    GameOver
};

enum class Difficulty {
    Easy,
    Normal,
    Hard
};

struct Explosion {
    Vector2 position;
    float age;
    float duration;
    Color color;
};

class Game {
    public:
        Game();
        ~Game();
        void Draw();
        void Update();
        void HandleInput();
        void StartGame();
        std::string GetDifficultyName() const;
        std::string GetStateText() const;
        bool run;
        GameState state;
        Difficulty difficulty;
        int lives;
        int score;
        int highscore;
        Music music;
    private:
        void DeleteInactiveLasers();
        std::vector<Obstacle> CreateObstacles();
        std::vector<Alien> CreateAliens();
        void MoveAliens();
        void MoveDownAliens(int distance); 
        void AlienShootLaser();
        void CheckForCollisions();
        void GameOver();
        void Reset();
        void InitGame();
        void ApplyDifficulty();
        void SelectNextDifficulty();
        void SelectPreviousDifficulty();
        void StartNextWave();
        void AddExplosion(Vector2 position, Color color);
        void UpdateExplosions();
        void DrawExplosions();
        void checkForHighscore();
        void saveHighscoreToFile(int highscore);
        int loadHighscoreFromFile();
        Spaceship spaceship;
        std::vector<Obstacle> obstacles;
        std::vector<Alien> aliens;
        int aliensDirection;
        int alienMoveStep;
        int alienLaserSpeed;
        std::vector<Laser> alienLasers;
        float alienLaserShootInterval;
        float timeLastAlienFired;
        MysteryShip mysteryship;
        float mysteryShipSpawnInterval;
        float timeLastSpawn;
        Sound explosionSound;
        std::vector<Explosion> explosions;
};

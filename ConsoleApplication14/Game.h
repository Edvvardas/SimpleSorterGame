#pragma once
#include <random>
#include "GameObject.h"
#include "Player.h"
#include "Renderer.h"
#include "BoxFactory.h"

class Game {
private:
    bool gameHasStarted;
    int difficulty;
    std::mt19937 gen;

    GameObject* currentObject;

    Player player;
    Renderer renderer;
    BoxFactory boxFactory;

    void showMenu();
    void waitForStart();
    void drawFrame();
    void handleInput();
    void update();
    void spawnNewObject();
    void processObjectAtEnd();
    void cleanupCurrentObject();

public:
    Game();
    ~Game();

    void run();
};

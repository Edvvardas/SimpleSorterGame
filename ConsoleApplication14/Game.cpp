#include "Game.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <conio.h>

Game::Game()
    : gameHasStarted(false),
    difficulty(1),
    gen(std::random_device{}()),
    currentObject(nullptr),
    boxFactory(gen) {
}

Game::~Game() {
    cleanupCurrentObject();
}

void Game::cleanupCurrentObject() {
    if (currentObject != nullptr) {
        delete currentObject;
        currentObject = nullptr;
    }
}

void Game::showMenu() {
    renderer.drawMenu();
    std::cin >> difficulty;

    if (difficulty < 1 || difficulty > 3) {
        difficulty = 1;
    }
}

void Game::waitForStart() {
    renderer.drawStartPrompt();

    while (!_kbhit()) {
    }

    gameHasStarted = true;
    spawnNewObject();
}

void Game::spawnNewObject() {
    cleanupCurrentObject();

    currentObject = boxFactory.createRandomBox();
}

void Game::drawFrame() {
    renderer.clearScreen();
    renderer.drawHeader(player.getLives());

    if (currentObject != nullptr) {
        renderer.drawGameObject(currentObject);
    }

    renderer.drawFooter(
        player.getDiverterLetter(),
        player.getPoints(),
        player.getCombo()
    );
}

void Game::handleInput() {
    if (_kbhit()) {
        char key = _getch();
        player.setDiverter(key);
    }
}

void Game::processObjectAtEnd() {
    if (currentObject == nullptr) {
        return;
    }

    bool matches = currentObject->matchesContainer(
        player.getDiverterLetter()
    );

    if (matches) {
        int pointValue = currentObject->getPointValue();
        player.handleCorrectCatch(pointValue);
    }
    else {
        if (currentObject->causesLifeLoss()) {
            player.handleWrongCatch();
            player.handleWrongCatch();

            int pointLoss = currentObject->getPointValue();
            player.removePoints(pointLoss);
        }
        else {
            player.handleWrongCatch();
        }
    }
}

void Game::update() {
    std::this_thread::sleep_for(
        std::chrono::milliseconds(30 / difficulty)
    );

    if (currentObject != nullptr) {
        currentObject->moveForward();

        if (currentObject->reachedEnd()) {
            processObjectAtEnd();
            spawnNewObject();
        }
    }
}

void Game::run() {
    showMenu();
    waitForStart();

    while (gameHasStarted && player.isAlive()) {
        drawFrame();
        handleInput();
        update();
    }

    renderer.drawGameOver(player.getPoints());
}

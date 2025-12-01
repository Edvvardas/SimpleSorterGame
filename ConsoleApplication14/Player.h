#pragma once
#include "ScoringStrategy.h"

class Player {
private:
    int lives;
    int points;
    int comboMultiplier;
    int diverterIndex;

 
    ScoringStrategy* scoringStrategy;

    void resetCombo();
    void increaseCombo();

public:
    Player();
    ~Player();

    void setScoringStrategy(ScoringStrategy* strategy);

    void setDiverter(char key);
    char getDiverterLetter() const;

    void addPoints(int basePoints);
    void removePoints(int pointsToRemove);

    void loseLife();

    int getLives() const;
    int getPoints() const;
    int getCombo() const;

    bool isAlive() const;

    void handleCorrectCatch(int pointValue);
    void handleWrongCatch();
};

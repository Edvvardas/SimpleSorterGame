#include "Player.h"

Player::Player()
    : lives(3), points(0), comboMultiplier(1), diverterIndex(1) {
    scoringStrategy = new NormalScoringStrategy();
}

Player::~Player() {
    delete scoringStrategy;
}

void Player::setScoringStrategy(ScoringStrategy* strategy) {
    if (scoringStrategy != nullptr) {
        delete scoringStrategy;
    }
    scoringStrategy = strategy;
}

void Player::setDiverter(char key) {
    if (key == '1') {
        diverterIndex = 0;
    }
    else if (key == '2') {
        diverterIndex = 1;
    }
    else if (key == '3') {
        diverterIndex = 2;
    }
}

char Player::getDiverterLetter() const {
    return 'a' + diverterIndex;
}

void Player::resetCombo() {
    comboMultiplier = scoringStrategy->updateCombo(comboMultiplier, false);
}

void Player::increaseCombo() {
    comboMultiplier = scoringStrategy->updateCombo(comboMultiplier, true);
}

void Player::addPoints(int basePoints) {
    int earnedPoints = scoringStrategy->calculateScore(basePoints, comboMultiplier);
    points += earnedPoints;
}

void Player::removePoints(int pointsToRemove) {
    points -= pointsToRemove;
    if (points < 0) {
        points = 0;
    }
}

void Player::loseLife() {
    if (lives > 0) {
        lives--;
    }
}

int Player::getLives() const {
    return lives;
}

int Player::getPoints() const {
    return points;
}

int Player::getCombo() const {
    return comboMultiplier;
}

bool Player::isAlive() const {
    return lives > 0;
}

void Player::handleCorrectCatch(int pointValue) {
    addPoints(pointValue);
    increaseCombo();
}

void Player::handleWrongCatch() {
    loseLife();
    resetCombo();
}

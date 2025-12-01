#pragma once
#include "GameObject.h"
#include <random>

class HeavyBox : public GameObject {
public:
    HeavyBox() : GameObject() {}

    void generateRandom(std::mt19937& gen) override {
        std::uniform_int_distribution<> dist(0, 2);
        letter = 'a' + dist(gen);
        position = 0;
    }

    int getPointValue() const override {
        return 50;
    }

    bool causesLifeLoss() const override {
        return true;
    }

    bool matchesContainer(char containerLetter) const override {
        return letter == containerLetter;
    }

    char getSymbol() const override {
        return '#';
    }

    bool hasSpecialDisplay() const override {
        return true;
    }
};

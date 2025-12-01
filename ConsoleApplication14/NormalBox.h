#pragma once
#include "GameObject.h"
#include <random>

class NormalBox : public GameObject {
public:
    NormalBox() : GameObject() {}

    void generateRandom(std::mt19937& gen) override {
        std::uniform_int_distribution<> dist(0, 2);
        letter = 'a' + dist(gen);
        position = 0;
    }

    int getPointValue() const override {
        return 10;
    }

    bool causesLifeLoss() const override {
        return false;
    }
};

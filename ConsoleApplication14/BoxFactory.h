#pragma once
#include "GameObject.h"
#include "NormalBox.h"
#include "BonusBox.h"
#include "HeavyBox.h"
#include <random>
#include <memory>



class BoxFactory {
private:
    std::mt19937& randomGenerator;

    static const int NORMAL_BOX_CHANCE = 6;
    static const int BONUS_BOX_CHANCE = 8;

public:
    explicit BoxFactory(std::mt19937& gen) : randomGenerator(gen) {}

    GameObject* createRandomBox() {
        std::uniform_int_distribution<> typeDist(1, 10);
        int objectType = typeDist(randomGenerator);

        GameObject* box = nullptr;

        if (objectType <= NORMAL_BOX_CHANCE) {
            box = createNormalBox();
        }
        else if (objectType <= BONUS_BOX_CHANCE) {
            box = createBonusBox();
        }
        else {
            box = createHeavyBox();
        }

        if (box != nullptr) {
            box->generateRandom(randomGenerator);
        }

        return box;
    }

    GameObject* createNormalBox() {
        return new NormalBox();
    }

    GameObject* createBonusBox() {
        return new BonusBox();
    }

    GameObject* createHeavyBox() {
        return new HeavyBox();
    }
};

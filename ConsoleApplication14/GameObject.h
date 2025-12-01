#pragma once
#include <random>

class GameObject {
protected:
    char letter;
    int position;

public:
    GameObject() : letter('a'), position(0) {}
    virtual ~GameObject() = default;

    virtual void generateRandom(std::mt19937& gen) = 0;

    virtual void moveForward() {
        position++;
    }

    virtual bool reachedEnd() const {
        return position > 50;
    }

    virtual int getPointValue() const = 0;
    virtual bool causesLifeLoss() const = 0;

    char getLetter() const {
        return letter;
    }

    int getPosition() const {
        return position;
    }

    void reset() {
        position = 0;
    }

    virtual bool matchesContainer(char containerLetter) const {
        return letter == containerLetter;
    }

    virtual char getSymbol() const {
        return letter;
    }

    virtual bool hasSpecialDisplay() const {
        return false;
    }
};

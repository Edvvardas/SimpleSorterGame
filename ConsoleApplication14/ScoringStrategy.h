#pragma once


class ScoringStrategy {
public:
    virtual ~ScoringStrategy() = default;
    virtual int calculateScore(int basePoints, int comboMultiplier) const = 0;
    virtual int updateCombo(int currentCombo, bool isCorrect) const = 0;
};


class NormalScoringStrategy : public ScoringStrategy {
public:
    int calculateScore(int basePoints, int comboMultiplier) const override {
        return basePoints + comboMultiplier;
    }

    int updateCombo(int currentCombo, bool isCorrect) const override {
        if (isCorrect) {
            return currentCombo + 5;
        }
        else {
            return 1;
        }
    }
};

class AggressiveScoringStrategy : public ScoringStrategy {
public:
    int calculateScore(int basePoints, int comboMultiplier) const override {
        return basePoints * (1 + comboMultiplier / 10);
    }

    int updateCombo(int currentCombo, bool isCorrect) const override {
        if (isCorrect) {
            return currentCombo + 10;
        }
        else {
            return currentCombo / 2;
        }
    }
};

class ConservativeScoringStrategy : public ScoringStrategy {
public:
    int calculateScore(int basePoints, int comboMultiplier) const override {
        return basePoints + (comboMultiplier / 2);
    }

    int updateCombo(int currentCombo, bool isCorrect) const override {
        if (isCorrect) {
            return currentCombo + 2;
        }
        else {
            return 1;
        }
    }
};

#pragma once
#include <iostream>
#include <string>
#include "GameObject.h"

class Renderer {
public:
    void clearScreen() const {
        system("cls");
    }

    void drawHeader(int lives) const {
        std::cout << "---------------------------------" << std::endl;
        std::cout << "Remaining lives: " << lives << "|" << std::endl;
        std::cout << "---------------------------------" << std::endl;
    }

    void drawGameObject(const GameObject* obj) const {
        std::cout << "=====================================================================" << std::endl;
        std::cout << std::string(obj->getPosition(), ' ') << " _______" << std::endl;

        if (obj->hasSpecialDisplay()) {
            std::cout << std::string(obj->getPosition(), ' ') << "|  " << obj->getSymbol() << ":" << obj->getLetter() << " |" << std::endl;
        } else {
            std::cout << std::string(obj->getPosition(), ' ') << "|   " << obj->getLetter() << "  |" << std::endl;
        }

        std::cout << std::string(obj->getPosition(), ' ') << " -------" << std::endl;
        std::cout << "=====================================================================" << std::endl;
    }

    void drawFooter(char containerLetter, int points, int combo) const {
        std::cout << "Prijungtas konteineris skirtas " << containerLetter << " dezems" << std::endl;
        std::cout << "Taskai: " << points << " | Combo: +" << combo << std::endl;
    }

    void drawMenu() const {
        std::cout << "++++++++++++++++++++++++++++++++++++++++++++++++++++++++" << std::endl;
        std::cout << "+ Pasirinkite zaidimo sunkuma:                         +" << std::endl;
        std::cout << "+ 1) Easy                                              +" << std::endl;
        std::cout << "+ 2) Normal                                            +" << std::endl;
        std::cout << "+ 3) Hard                                              +" << std::endl;
        std::cout << "++++++++++++++++++++++++++++++++++++++++++++++++++++++++" << std::endl;
        std::cout << "Iveskite skaiciu: ";
    }

    void drawGameOver(int finalPoints) const {
        clearScreen();
        std::cout << "Zaidimas baigtas!" << std::endl;
        std::cout << "Surinkote: " << finalPoints << " tasku." << std::endl;
    }

    void drawStartPrompt() const {
        std::cout << "Paspauskite enter jei norite pradeti zaidima...";
    }
};

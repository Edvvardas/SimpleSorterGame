#include <iostream>
#include <string>
#include <vector> 
#include <queue> 
#include <random> 
#include <thread> 
#include <chrono> 
#include <conio.h> 
#include <iomanip>



using namespace std;

class Box {


private:
    char letter;
    int position;

public:
    Box() : letter('a'), position(0) {}

    void generateRandom(mt19937& gen) {
        uniform_int_distribution<> dist(0, 2);
        letter = 'a' + dist(gen);
        position = 0;
    }

    void moveForward() { position++; }

    bool reachedEnd() const {
        return position > 50;
    }

    char getLetter() const {
        return letter;
    }

    int getPosition() const {
        return position;
    }

    void reset() {
        position = 0;
    }
};


class Player {

private:
    int lives;
    int points;
    int comboMultiplier;
    int diverter;

public:
    Player() : lives(3), points(0), comboMultiplier(1), diverter(1) {}

    void setDiverter(char key) {
        if (key == '1') diverter = 0;
        else if (key == '2') diverter = 1;
        else if (key == '3') diverter = 2;
    }

    char getDiverterLetter() const { return 'a' + diverter; }

    void correctCatch() {
        points += 10 + comboMultiplier;
        comboMultiplier += 5;
    }

    void wrongCatch() {
        lives--;
        comboMultiplier = 1;
    }

    int getLives() const {
        return lives;
    }
    int getPoints() const {
        return points;
    }
    int getCombo() const {
        return comboMultiplier;
    }

    bool isAlive() const {
        return lives > 0;
    }
};


class Game {
private:
    bool gameHasStarted;
    int difficulty;
    mt19937 gen;
    Box box;
    Player player;

public:
    Game() : gameHasStarted(false), difficulty(1), gen(random_device{}()) {}

    void showMenu() {
        cout << "++++++++++++++++++++++++++++++++++++++++++++++++++++++++" << endl;
        cout << "+ Pasirinkite zaidimo sunkuma:                         +" << endl;
        cout << "+ 1) Easy                                              +" << endl;
        cout << "+ 2) Normal                                            +" << endl;
        cout << "+ 3) Hard                                              +" << endl;
        cout << "++++++++++++++++++++++++++++++++++++++++++++++++++++++++" << endl;
        cout << "Iveskite skaiciu: ";
        cin >> difficulty;
        if (difficulty < 1 || difficulty > 3) difficulty = 1;
    }

    void waitForStart() {
        cout << "Paspauskite enter jei norite pradeti zaidima...";
        while (!_kbhit()) {}
        gameHasStarted = true;
        box.generateRandom(gen);
    }

    void drawFrame() {
        system("cls");
        cout << "---------------------------------" << endl;
        cout << "Remaining lives: " << player.getLives() << "|" << endl;
        cout << "---------------------------------" << endl;

        cout << "=====================================================================" << endl;
        cout << string(box.getPosition(), ' ') << " _______" << endl;
        cout << string(box.getPosition(), ' ') << "|   " << box.getLetter() << "  |" << endl;
        cout << string(box.getPosition(), ' ') << " -------" << endl;
        cout << "=====================================================================" << endl;

        cout << "Prijungtas konteineris skirtas " << player.getDiverterLetter() << " dezems" << endl;
        cout << "Taskai: " << player.getPoints() << " | Combo: +" << player.getCombo() << endl;
    }

    void handleInput() {
        if (_kbhit()) {
            char key = _getch();
            player.setDiverter(key);
        }
    }

    void update() {
        this_thread::sleep_for(chrono::milliseconds(30 / difficulty));
        box.moveForward();

        if (box.reachedEnd()) {
            if (player.getDiverterLetter() == box.getLetter()) {
                player.correctCatch();
            }
            else {
                player.wrongCatch();
            }
            box.generateRandom(gen);
        }
    }

    void run() {
        showMenu();
        waitForStart();

        while (gameHasStarted && player.isAlive()) {
            drawFrame();
            handleInput();
            update();
        }

        system("cls");
        cout << "Zaidimas baigtas!" << endl;
        cout << "Surinkote: " << player.getPoints() << " tasku." << endl;
    }
};


int main() {
    Game game;
    game.run();
    return 0;
}

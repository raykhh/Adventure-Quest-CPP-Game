#include "layout.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <cstddef>
std::byte myByte;

#define RESET       "\033[0m"
#define RED         "\033[91m"
#define GREEN       "\033[92m"
#define YELLOW      "\033[93m"
#define BLUE        "\033[94m"
#define MAGENTA     "\033[95m"
#define CYAN        "\033[96m"
#define WHITE_BOLD  "\033[97m"
#define BG_WHITE    "\033[47m"
using namespace std;

void displayTitle() {
    cout << BG_WHITE;
    cout << RED << "==========================================" << endl << RESET;
    cout << BG_WHITE;
    cout << RED << "||           KINGS OF EMPIRE            ||" << endl << RESET;
    cout << BG_WHITE;
    cout << RED << "||        STRATEGIC DEVASTATION         ||" << endl << RESET;
    cout << BG_WHITE;
    cout << RED << "==========================================" << endl << RESET;
    cout << "\nA game of strategy, conquest, and kingdom management!" << endl;
    cout << "Press Enter to continue...";
    cin.ignore();
}

void displayInstructions() {
    cout << GREEN << "\n=== INSTRUCTIONS ===" << endl << RESET;
    cout << GREEN << "1. Manage your kingdom's resources" << endl << RESET;
    cout << GREEN << "2. Train and command your army" << endl << RESET;
    cout << GREEN << "3. Engage in politics and make decisions" << endl << RESET;
    cout << GREEN << "4. Trade in the market and grow your economy" << endl << RESET;
    cout << GREEN << "5. Battle your opponent's kingdom" << endl;
    cout << MAGENTA << "\nThe goal is to defeat your opponent while keeping your kingdom prosperous." << endl << RESET;
}

int main() {
    cout << BG_WHITE;
    SetConsoleOutputCP(CP_UTF8);
    srand(static_cast<unsigned int>(time(nullptr)));


    displayTitle();
    displayInstructions();


    Game* kingdomQuest = new Game();


    kingdomQuest->startGame();


    bool gameOver = false;
    while (!gameOver) {

        kingdomQuest->displayStatus();


        kingdomQuest->nextTurn();


        if (!kingdomQuest->pps[0]->getIsAlive()) {
            cout << "\nPlayer 1 has been defeated! Player 2 wins!" << endl;
            gameOver = true;
        }
        else if (!kingdomQuest->pps[1]->getIsAlive()) {
            cout << "\nPlayer 2 has been defeated! Player 1 wins!" << endl;
            gameOver = true;
        }


        if (!gameOver) {
            char choice;
            cout << "\nContinue playing? (y/n): ";
            cin >> choice;
            if (tolower(choice) != 'y') {
                gameOver = true;
            }
        }
    }


    delete kingdomQuest;

    cout << "\nThanks for playing Kings of Empire!" << endl;

    return 0;
}
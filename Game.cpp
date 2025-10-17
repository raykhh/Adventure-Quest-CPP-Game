#include "layout.h"
#include <iostream>
using namespace std;

#define BOLD "\033[1m"
#define RESET "\033[0m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define CYAN "\033[1;36m"
#define MAGENTA "\033[1;35m"

Game::Game() {
    pps[0] = new Player;
    pps[1] = new Player;
    /*gameMap = new Map();*/
    turnCount = 0;
}

void Game::startGame() {
    cout << BOLD << CYAN << "WELCOME TO Kings of Empire !!!\n" << RESET;
    cout << BOLD << GREEN << "P1 - Enter your details:\n" << RESET;
    pps[0]->inputPlayerInfo();
    cout << BOLD << GREEN << "P2 - Enter your details:\n" << RESET;
    pps[1]->inputPlayerInfo();

    cout << BOLD << YELLOW << "GAME START !!!\n" << RESET;
}

void Game::nextTurn() {
    if (turnCount % 2 == 0) { // Player 1's turn
        if (pps[0]->getIsAlive()) {
            cout << BOLD << GREEN << "P1 TURN INITIATE !!\n" << RESET;
            pps[0]->takeTurn(pps[1]); // Pass Player 2 as the opponent
        }
        else {
            cout << BOLD << RED << "P1 IS DEAD !!!\n" << RESET;
        }
    }
    else { // Player 2's turn
        if (pps[1]->getIsAlive()) {
            cout << BOLD << MAGENTA << "P2 TURN INITIATE !!\n" << RESET;
            pps[1]->takeTurn(pps[0]); // Pass Player 1 as the opponent
        }
        else {
            cout << BOLD << RED << "P2 IS DEAD !!!\n" << RESET;
        }
    }
    turnCount++; // Increment turn count after each turn
}

void Game::saveGame() {}
void Game::loadGame() {}

void Game::displayStatus() {
    cout << BOLD << YELLOW << "GAME STATUS !!!\n" << RESET;
    pps[0]->displayPlayer();
    pps[1]->displayPlayer();
}

Game::~Game() {
    delete pps[0];
    delete pps[1];
}

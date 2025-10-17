#pragma execution_character_set("utf-8")
#include "layout.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;
#define CYAN "\033[1;36m"
#define RESET       "\033[0m"
Player::Player() {
    kingdom = new Kingdom();
    isAlive = true;
    name = "";
}
Player::Player(Kingdom* a, string b) {
    kingdom = a;
    isAlive = true;
    name = b;
}
void Player::inputPlayerInfo() {
    cout << "Enter player name: ";
    getline(cin, name);
}
void Player::SendMessage() {
    cout << "Enter your message: ";
    getline(cin, message);
}

void Player::OpenMessage() {
    cout << "Message received: " << received << endl;
}

void Player::ReplyMessage() {
    cout << "Enter your reply: ";
    getline(cin, received);
}
void Player::takeTurn(Player* opp) {
    ofstream file("kingdom_log.txt", ios::app);
    if (!file) {
        cerr << "Error opening file for logging.\n";
        return;
    }

    ostream& console = cout; // Define 'console' as a reference to 'cout'  

    int option = -1;
    while (option != 0) {
        cout << "\n=== " << name << "'s Turn ===" << endl;
        wcout << CYAN << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n" << RESET;
        wcout << CYAN << "┃                                                                                                                                              ┃\n" << RESET;
        wcout << CYAN << "┃  1. View Kingdom   |  2. Train Army   |  3. Attack Opponent   |  4. Access Shop   |  5. Use Politics   |  6. Use Bank                        ┃" << endl << RESET;
        wcout << CYAN << "┃  7. Manage Resources   |  8. Add Army   |  9. Communicate with OPP   |  0. Return                                                            ┃\n" << RESET;
        wcout << CYAN << "┃                                                                                                                                              ┃\n" << RESET;
        wcout << CYAN << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n" << RESET;

        cout << "CHOOSE - ENTER 0 TO END TURN: ";
        cin >> option;
        cin.ignore();

        switch (option) {
        case 0:
            cout << "Ending turn...\n";
            break;
        case 1:
            kingdom->displayKingdom();
            break;
        case 2:
            kingdom->army->trainArmy();
            break;
        case 3:
            cout << "INITIATING ATTACK ON OPPONENT !\n";
            kingdom->army->attackSimulation();
            if (opp->getKingdom()->army->getSoldierCount() > 0) {
                cout << "Opponent's army suffers casualties!\n";
                opp->getKingdom()->army->attackSimulation();
            }
            break;
        case 4:
            kingdom->getMarket()->buyItems(kingdom->getBank(), kingdom->getResources());
            break;
        case 5:
            kingdom->getPolitics()->displayPolitics(console, file);
            kingdom->getPolitics()->handleBribery();
            break;
        case 6: {
            kingdom->getBank()->displayBank(console, file);
            int option2;
            cout << "WHAT WOULD YOU LIKE TO DO:\n";
            cout << "1. Withdraw\n2. Deposit\n3. Take Loan\n4. Repay Loan\n5. Audit Report\nENTER OPTION: ";
            cin >> option2;
            if (option2 == 1) {
                int amt;
                cout << "Enter amount you'd like to withdraw: ";
                cin >> amt;
                kingdom->getBank()->withdraw(amt);
            }
            else if (option2 == 2) {
                int amt;
                cout << "Enter amount you'd like to deposit: ";
                cin >> amt;
                kingdom->getBank()->deposit(amt);
            }
            else if (option2 == 3) {
                kingdom->getBank()->takeLoan();
            }
            else if (option2 == 4) {
                kingdom->getBank()->repayLoan();
            }
            else if (option2 == 5) {
                kingdom->getBank()->displayBank(console, file);
            }
            else {
                cout << "Invalid option selected\n";
            }
            break;
        }
        case 7: {
            kingdom->getResources()->displayResources(console, file);
            int resourceOption;
            cout << "\nRESOURCE MANAGEMENT:\n";
            cout << "1. Check for Shortages\n";
            cout << "2. Distribute Food Rations\n";
            cout << "ENTER OPTION: ";
            cin >> resourceOption;

            if (resourceOption == 1) {
                kingdom->getResources()->checkShortage();
            }
            else if (resourceOption == 2) {
                kingdom->getResources()->distributeRations(kingdom->getPopulation());
            }
            else {
                cout << "Invalid option selected\n";
            }
            break;

        }
        case 8:
            kingdom->army->addSoldier();
            break;

        case 9:
            int commChoice;
            cout << "\n--- Communication Menu ---\n";
            cout << "1. Check received messages\n";
            cout << "2. Send a new message\n";
            cout << "Enter choice: ";
            cin >> commChoice;
            cin.ignore();

            if (commChoice == 1) {
                if (!received.empty()) {
                    cout << "\n--- Received Message ---\n";
                    cout << received << endl;

                    char replyChoice;
                    cout << "\nWould you like to reply? (Y/N): ";
                    cin >> replyChoice;
                    cin.ignore();
                    if (replyChoice == 'Y' || replyChoice == 'y') {
                        cout << "Enter your reply: ";
                        getline(cin, message);
                        opp->received = message;
                        cout << "Reply sent.\n";
                    }
                }
                else {
                    cout << "No new messages.\n";
                }
            }
            else if (commChoice == 2) {
                cout << "Enter your message to opponent: ";
                getline(cin, message);
                opp->received = message;
                cout << "Message sent to opponent.\n";
            }
            else {
                cout << "Invalid communication choice.\n";
            }
            break;

        default:
            cout << "INVALID CHOICE !\n";

        }
    }
}
Kingdom* Player::getKingdom() {
    return kingdom;
}
bool Player::getIsAlive() {
    return isAlive;
}
void Player::setIsAlive(bool a) {
    isAlive = a;
}
void Player::displayPlayer() {
    cout << "Player Name: " << name << endl;
    if (isAlive)
        cout << "Status: Alive" << endl;
    else
        cout << "Status: Defeated" << endl;
    kingdom->displayKingdom();
}
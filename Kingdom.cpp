#include "layout.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

string received;
string message;
Kingdom::Kingdom() {
    population = new Population();
    army = new Army();
    politics = new Politics();
    bank = new Bank();
    markets = new Market();
    resources = new Resources();

}
void Kingdom::displayKingdom() {
    ofstream file("kingdom_log.txt", ios::app);
    if (!file) {
        cerr << "Error opening file for logging.\n";
        return;
    }

    dualOutput(file, "KINGDOM STATUS !!\n");
    dualOutput(file, "----------------------\n\n");

    dualOutput(file, "Population:\n");
    population->displayPop(cout, file);
    dualOutput(file, "\n");

    dualOutput(file, "Army:\n");
    dualOutput(file, "----------------------\n");
    army->displayArmy(cout, file);
    dualOutput(file, "\n");

    dualOutput(file, "Politics:\n");
    dualOutput(file, "----------------------\n");
    politics->displayPolitics(cout, file);

    dualOutput(file, "Bank:\n");
    bank->displayBank(cout, file);

    dualOutput(file, "Market:\n");
    dualOutput(file, "----------------------\n");
    markets->displayMarket(cout, file);

    dualOutput(file, "Resources:\n");
    resources->displayResources(cout, file);

    file.close();
}
Bank* Kingdom::getBank() {
    return bank;
}
Population* Kingdom::getPopulation() {
    return population;
}
Politics* Kingdom::getPolitics() {
    return politics;
}
Market* Kingdom::getMarket() {
    return markets;
}
Resources* Kingdom::getResources() {
    return resources;
}
void SendMessage() {
    cout << "Enter your message: ";
    getline(cin, message);
}

void OpenMessage() {
    cout << "Message received: " << received << endl;
}
void ReplyMessage() {
    cout << "Enter your reply: ";
    getline(cin, received);
}
Kingdom::~Kingdom() {
    delete population;
    delete politics;
    delete bank;
    delete markets;
    delete resources;
}
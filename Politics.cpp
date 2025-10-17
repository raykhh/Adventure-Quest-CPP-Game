#include "layout.h"
#include <iostream>
#include <string>
#include <windows.h>

Politics::Politics() {
    currentLeader = new King();
    currentLeader->inputLeader();
    corruptionLevel = 20;
}
void Politics::electLeader(int type) {
    delete currentLeader;

    if (type == 1) {
        eleccy();
        currentLeader = new King();

    }
    else if (type == 2) {
        eleccy();
        currentLeader = new Commander();
    }
    else {
        cout << "Invalid choice, default: King.\n";
        eleccy();
        currentLeader = new King();
    }
    corruptionLevel = 20;
}
void Politics::handleBribery() {
    int bribe = rand() % 10 + 5;
    corruptionLevel += bribe;
    if (corruptionLevel > 100)
        corruptionLevel = 100;
    cout << "Corruption increased by " << bribe << " - Current: " << corruptionLevel << endl;
}
void Politics::displayPolitics(ostream& console, ostream& file) {
    dualOutput(file, "\nPOLITICAL STATUS\n");
    dualOutput(file, "Corruption lvl: " + to_string(corruptionLevel) + "\n");
    dualOutput(file, "----------------------\n\n");
}
void Politics::applyPolicies() {
    cout << "\nApplying leader's policies:\n";
    currentLeader->govern();
}
void Politics::coup() {
    if (corruptionLevel > 70) {
        cout << "A coup has occurred due to high corruption and the leader has been overthrown !!\n";
        delete currentLeader;
        int genRandom = rand() % 2;
        if (genRandom == 0) {
            cout << "\nMARTIAL LAW !!\n";
            currentLeader = new Commander();
            currentLeader->inputLeader();
            corruptionLevel = 30;
        }
        else {
            cout << "Coup neutralized, new leader must rise...\n";
            currentLeader = new King();
            currentLeader->inputLeader();
            corruptionLevel = 50;
        }
    }
}
void Politics::manageGov() {

}
Politics::~Politics() {
    delete currentLeader;
}
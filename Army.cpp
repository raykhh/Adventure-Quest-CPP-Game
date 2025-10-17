#include "layout.h"
#include <iostream>
#include <string>
using namespace std;

Soldier::Soldier() {
    strength = 10;
    health = 100;
    experience = 0;
}
void Soldier::train() {
    strength += 5;
    experience += 10;
}
void Soldier::takeDamage(int dmg) {
    health -= dmg;
    if (health < 0)
        health = 0;
}
void Soldier::dealDamage(Soldier* opp) const {
    if (opp == nullptr) return;

    int dmg = strength * 2;
    opp->takeDamage(dmg);
}
bool Soldier::isAlive() const {
    return health > 0;
}
void Soldier::displaySoldier(ostream& console, ostream& file) const {
    cout << "HP: " << health << ", STR: " << strength << ", EXP: " << experience << endl;
}
int Soldier::getStrength() const {
    return strength;
}

int Soldier::getHealth() const {
    return health;
}

int Soldier::getExp() const {
    return experience;
}
Soldier::~Soldier() {}


Army::Army() : Soldier() {
    capacity = MAX_ARMY;
    count = 0;
    soldiers = new Soldier * [capacity];
    for (int i = 0; i < capacity; i++) {
        soldiers[i] = nullptr;
    }
}
void Army::addSoldier() {
    if (count < capacity) {
        soldiers[count] = new Soldier();
        count++;
    }
    else {
        cout << "Army is at full capacity!" << endl;
    }
}
void Army::trainArmy() {
    for (int i = 0; i < count; i++) {
        if (soldiers[i] != nullptr) {
            soldiers[i]->train();
        }
    }
}
void Army::displayArmy(ostream& console, ostream& file) const {
    dualOutput(file, "\nArmy: " + to_string(count) + " soldiers -\n");

    for (int i = 0; i < count && i < 10; i++) {
        if (soldiers[i] != nullptr) {
            string header = "Soldier #" + to_string(i + 1) + ": ";
            dualOutput(file, header);
            soldiers[i]->displaySoldier(console, file);
        }
    }

    if (count > 10) {
        dualOutput(file, "..." + to_string(count - 10) + " more soldiers not shown\n");
    }

    dualOutput(file, "-----------------------\n\n");
}

void Army::attackSimulation() {
    if (count == 0) {
        cout << "No soldiers in the army to attack." << endl;
        return;
    }
    cout << "Simulating an attack...\n";


    int totalDamage = 0;
    for (int i = 0; i < count; i++) {
        if (soldiers[i] != nullptr) {
            totalDamage += soldiers[i]->getStrength();
        }
    }


    for (int i = 0; i < count; i++) {
        if (soldiers[i] != nullptr) {
            int dmg = 5 + (rand() % 10);
            soldiers[i]->takeDamage(dmg);
        }
    }


    int aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if (soldiers[i] != nullptr && soldiers[i]->isAlive()) {
            if (i != aliveCount) {
                Soldier* temp = soldiers[aliveCount];
                soldiers[aliveCount] = soldiers[i];
                soldiers[i] = temp;
            }
            aliveCount++;
        }
    }


    for (int i = aliveCount; i < count; i++) {
        delete soldiers[i];
        soldiers[i] = nullptr;
    }

    int casualties = count - aliveCount;
    count = aliveCount;

    cout << "Attack complete. Casualties: " << casualties << ". Surviving soldiers: " << count << endl;
}
int Army::getSoldierCount() const {
    return count;
}

Army::~Army() {
    for (int i = 0; i < capacity; i++) {
        if (soldiers[i] != nullptr) {
            delete soldiers[i];
            soldiers[i] = nullptr;
        }
    }
    delete[] soldiers;
    soldiers = nullptr;
}
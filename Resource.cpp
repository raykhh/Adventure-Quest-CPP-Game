#include<iostream>
#include<cstring> 
#include "h1.h"
using namespace std;

Resources::Resources() {
    wood = 100;
    tech = 100;
    food = 200;
    entertainment = 50;
    gold = 150;
}
void Resources::addResources(const char* type, int amount) {
    if (strcmp(type, "wood") == 0)
        wood += amount;
    else if (strcmp(type, "entertainment") == 0)
        entertainment += amount;
    else if (strcmp(type, "food") == 0)
        food += amount;
    else if (strcmp(type, "tech") == 0)
        tech += amount;
    else if (strcmp(type, "gold") == 0)
        gold += amount;
    else
        cout << "Invalid resource type\n";
}
void Resources::consumeResources(const char* type, int amount, Population* pop) {
    if (strcmp(type, "wood") == 0) {
        wood -= amount;
        if (wood < 0)
            wood = 0;
    }
    else if (strcmp(type, "entertainment") == 0) {
        entertainment -= amount;
        if (entertainment < 0)
            entertainment = 0;
    }
    else if (strcmp(type, "food") == 0) {
        food -= amount;
        if (pop != nullptr) {
            pop->foodSupply -= amount;
            if (pop->foodSupply < 0)
                pop->foodSupply = 0;
        }
        if (food < 0)
            food = 0;
    }
    else if (strcmp(type, "tech") == 0) {
        tech -= amount;
        if (tech < 0)
            tech = 0;
    }
    else if (strcmp(type, "gold") == 0) {
        gold -= amount;
        if (gold < 0)
            gold = 0;
    }
    else
        cout << "Invalid resource type\n";
}
void Resources::displayResources(ostream& console, ostream& file) {
    dualOutput(file, "---------------------\n");
    dualOutput(file, "Resource Stockpile:\n");
    dualOutput(file, "Wood: " + to_string(wood) + "\n");
    dualOutput(file, "Entertainment: " + to_string(entertainment) + "\n");
    dualOutput(file, "Food: " + to_string(food) + "\n");
    dualOutput(file, "Tech: " + to_string(tech) + "\n");
    dualOutput(file, "Gold: " + to_string(gold) + "\n");
    dualOutput(file, "---------------------\n\n");
}
void Resources::checkShortage() {
    if (food < 50) cout << "Food low! People can starve.\n";
    if (wood < 30) cout << "Wood supplies low � Oh no problem.\n";
    if (gold < 25) cout << "Gold reserves low. Economy at risk.\n";
}
void Resources::distributeRations(Population* pop) {
    if (pop == nullptr) {
        cout << "Error: No population to feed.\n";
        return;
    }

    int ppl = pop->getPop();
    int required = ppl / 2;

    if (food >= required) {
        food -= required;
        pop->foodSupply += required; // population ki foodsupply mein giv giv
        cout << ppl << " people fed with " << required << " food.\n";
    }
    else {
        cout << "Out of food !! Riots or disease may follow.\n";
        pop->foodSupply += food;
        food = 0;
    }
}
int Resources::getResource(const char* type) {
    if (strcmp(type, "wood") == 0)
        return wood;
    if (strcmp(type, "entertainment") == 0)
        return entertainment;
    if (strcmp(type, "food") == 0)
        return food;
    if (strcmp(type, "tech") == 0)
        return tech;
    if (strcmp(type, "gold") == 0)
        return gold;
    return -1;
}
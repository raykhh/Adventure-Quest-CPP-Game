#include "layout.h"
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

Leader::Leader() {
	name = "";
	suppRating = 80;
	Leader::inputLeader();
}
void Leader::eleccy() {
	int ppl = (int)kk->getPopulation()->getPop();
	cout << "New leader must be selected via votes !!\n";
	cout << "TABULATING VOTES OUT OF " << ppl << " people.\n";
	Sleep(1000);
	cout << ".";
	Sleep(1000);
	cout << ".";
	Sleep(1000);
	int genRandom = (rand() % 9) + 2;
	if ((genRandom * ppl) > ((int)0.5 * ppl)) {
		cout << "\nA NEW LEADER HAS BEEN ELECTED !!\n";
		inputLeader();
	}
	else {
		cout << "Not enough votes calculated !!\n";
	}
}
void Leader::inputLeader() {
	cout << "Enter leader name: ";
	getline(cin, name);
	suppRating = 80;
}
void Leader::govern() {
	cout << name << " is governing !" << endl;
}
Leader::~Leader() {}

King::King() : Leader() {
	popularity = 80;
	wealth = 1000;
}
void King::die() {
	cout << "King has died, a new one must be elected !!\nMorale decreased !!\n";
	popularity = 0;
	wealth = 0;
	kk->getPopulation()->morale -= 30;
	if (kk->getPopulation()->morale < 0)
		kk->getPopulation()->morale = 0;
	kk->getPolitics()->electLeader(1);
}
void King::collectTaxes() {
	cout << "Taxes have been collected !!\n";
	wealth += 1000;
}
void King::govern() {
	cout << "King is governing !!\nMorale increased !!\n";
	popularity += 10;
	if (popularity > 100)
		popularity = 100;
	suppRating += 10;
	if (suppRating > 100)
		suppRating = 100;
	kk->getPopulation()->morale += 5;
	if (kk->getPopulation()->morale > 100)
		kk->getPopulation()->morale = 100;
}
void King::displayLeader() const {
	cout << "King: " << name << endl;
	cout << "Popularity: " << popularity << endl;
	cout << "Support Rating: " << suppRating << endl;
	cout << "Wealth: " << wealth << endl;
}
King::~King() {};

Commander::Commander() : Leader() {
	skillLevel = 6;
	moraleBoost = 70;
	corruption = 3;
}
void Commander::die() {
	cout << "Current commander has died, new one must be elected !!\nMorale decreased !!\n";
	kk->getPopulation()->morale -= 30;
	if (kk->getPopulation()->morale < 0)
		kk->getPopulation()->morale = 0;
	kk->getPolitics()->electLeader(2);
}
void Commander::govern() {
	cout << "Commander is leading !! - Morale increased !!\n";
	leadArmy();
	trainSoldiers(20);
	kk->getPopulation()->morale += 5;
	if (kk->getPopulation()->morale > 100)
		kk->getPopulation()->morale = 100;
	moraleBoost += 10;
	corruption -= 10;
	suppRating += 10;
	if (suppRating > 100)
		suppRating = 100;
}
void Commander::leadArmy() {
	cout << "Commander is leading !!\n";
	kk->army->attackSimulation();
	skillLevel += 2;
	suppRating += 10;
	if (suppRating > 100)
		suppRating = 100;
}
void Commander::trainSoldiers(int a) {
	cout << "Commander is training soldier !!\n";
	skillLevel += 2;
	suppRating += 10;
	if (suppRating > 100)
		suppRating = 100;
	moraleBoost += 10;
	kk->army->trainArmy();
}
void Commander::getBribed(double a) {
	cout << "Commander gets bribed - Corruption increases !!\n";
	kk->getPolitics()->handleBribery();
	kk->getPopulation()->morale -= 30;
	if (kk->getPopulation()->morale < 0)
		kk->getPopulation()->morale = 0;
}
MerchantGuildLeader::MerchantGuildLeader() {
	tradeInfluence = 20;
	trustLevel = 4;
}
void MerchantGuildLeader::govern() {
	cout << "Merchant Leader is cooking something... " << endl;
	kk->getMarket()->applyGuildPressure();
	trustLevel += 10;
	if (trustLevel > 100) {
		trustLevel = 100;
	}
}
void MerchantGuildLeader::negotiateTrade() {
	cout << "Negotiating..." << endl;
	tradeInfluence += 1;
}
void MerchantGuildLeader::setFairPrices() {
	cout << "Sets a Fair MarketPlace: " << endl;
	kk->getMarket()->updatePrices();
	tradeInfluence += 5;
}
void MerchantGuildLeader::displayLeader() {
	cout << "Merchant Guild Leader Name: " << name << endl;
	cout << "Trade Influence: " << tradeInfluence << endl;
	cout << "Trust Level: " << trustLevel << endl;
}

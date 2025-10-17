#include<iostream>
#include "layout.h"
using namespace std;

Market::Market() {
	itemPrices[0] = 50; // entertainment
	itemPrices[1] = 60; // tech
	itemPrices[2] = 30; // food
	itemPrices[3] = 40; // wood
	itemPrices[4] = 80; // gold
}
void Market::updatePrices() {
	for (int i = 0; i < 5; i++) {
		int genRandom = (rand() % 11) + 5;
		int probability = rand() % 2;
		if (probability == 1) {
			itemPrices[i] += genRandom;
			continue;
		}
		else if (probability == 0) {
			itemPrices[i] -= genRandom;
			if (itemPrices[i] < 1)
				itemPrices[i] = 1;
			continue;
		}
	}
}
int Market::getPrice(int x) {
	if ((x >= 0) && (x <= 4)) {
		return itemPrices[x];
	}
	return -1;
}
void Market::buyItems(Bank* bank, Resources* resources) {
	cout << "\n=== SHOP ===\n";
	cout << "Press 0 to buy entertainment thingies. Price: " << getPrice(0) << endl;
	cout << "Press 1 to buy tech gadgets. Price: " << getPrice(1) << endl;
	cout << "Press 2 to buy food. Price: " << getPrice(2) << endl;
	cout << "Press 3 to buy wood. Price: " << getPrice(3) << endl;
	cout << "Press 4 to buy gold. Price: " << getPrice(4) << endl;
	cout << "ENTER: ";
	int x, num;
	cin >> x;
	switch (x) {
	case 0:
		cout << "How much entertainment thingies: ";
		cin >> num;
		if (bank->getBalance() < (num * itemPrices[0])) {
			cout << "Not enough money in treasury.\n";
			break;
		}
		else {
			bank->treasury -= (num * itemPrices[0]);
			cout << num << " entertainment thingies bought for " << (num * itemPrices[0]) << endl;
			resources->addResources("entertainment", num);
			break;
		}
	case 1:
		cout << "How much tech gadgets: ";
		cin >> num;
		if (bank->getBalance() < (num * itemPrices[1])) {
			cout << "Not enough money in treasury.\n";
			break;
		}
		else {
			bank->treasury -= (num * itemPrices[1]);
			cout << num << " tech gadgets bought for " << (num * itemPrices[1]) << endl;
			resources->addResources("tech", num);
			break;
		}
	case 2:
		cout << "How much food: ";
		cin >> num;
		if (bank->getBalance() < (num * itemPrices[2])) {
			cout << "Not enough money in treasury.\n";
			break;
		}
		else {
			bank->treasury -= (num * itemPrices[2]);
			cout << num << " food bought for " << (num * itemPrices[2]) << endl;
			resources->addResources("food", num);
			break;
		}
	case 3:
		cout << "How much wood: ";
		cin >> num;
		if (bank->getBalance() < (num * itemPrices[3])) {
			cout << "Not enough money in treasury.\n";
			break;
		}
		else {
			bank->treasury -= (num * itemPrices[3]);
			cout << num << " wood bought for " << (num * itemPrices[3]) << endl;
			resources->addResources("wood", num);
			break;
		}
	case 4:
		cout << "How much gold: ";
		cin >> num;
		if (bank->getBalance() < (num * itemPrices[4])) {
			cout << "Not enough money in treasury.\n";
			break;
		}
		else {
			bank->treasury -= (num * itemPrices[4]);
			cout << num << " gold bought for " << (num * itemPrices[4]) << endl;
			resources->addResources("gold", num);
			break;
		}
	default:
		cout << "INVALID CHOICE, EXITING !\n";
		break;
	}
}
void Market::applyGuildPressure() {
	int genRandom = rand() % 100;
	if (genRandom < 40) {
		cout << "Merchant Guild supports you! Prices dropped.\n";
		for (int i = 0; i < 5; i++) {
			itemPrices[i] -= itemPrices[i] * 0.15;
			if (itemPrices[i] < 1)
				itemPrices[i] = 1;
		}
	}
	else if (genRandom < 80) {
		cout << "Merchant Guild neutral. Prices unchanged.\n";
	}
	else {
		cout << "Merchant Guild mad! Prices inflated.\n";
		for (int i = 0; i < 5; i++) {
			itemPrices[i] += itemPrices[i] * 0.2;
		}
	}
}
void Market::marketCrash() {
	cout << "MARKET CRASH! Prices cut in half!\n";
	for (int i = 0; i < 5; i++) {
		itemPrices[i] /= 2;
		if (itemPrices[i] < 1)
			itemPrices[i] = 1;
	}
}
void Market::displayMarket(ostream& console, ostream& file) {
	dualOutput(file, "\n=== SHOP ===\n");
	dualOutput(file, "Entertainment. Price: " + to_string(getPrice(0)) + "\n");
	dualOutput(file, "Tech gadgets. Price: " + to_string(getPrice(1)) + "\n");
	dualOutput(file, "Food. Price: " + to_string(getPrice(2)) + "\n");
	dualOutput(file, "Wood. Price: " + to_string(getPrice(3)) + "\n");
	dualOutput(file, "Gold. Price: " + to_string(getPrice(4)) + "\n");
	dualOutput(file, "---------------------\n\n");
}

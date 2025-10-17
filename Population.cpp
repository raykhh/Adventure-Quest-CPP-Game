#include "layout.h"
#include <iostream>
#include <string>
#include <cstdlib> 
using namespace std;
#define WHITE       "\033[37m"
#define BG_BLUE        "\033[44m"
Population::Population() {
	peasants = 20000;
	merchants = 5000;
	nobles = 1000;
	soldiers = 10000;
	foodSupply = 10000;
	growthRate = 100;
	morale = 70;
}

void Population::updatePop() {
	double growthFactor = static_cast<double>(growthRate) / 1000.0;
	if (foodSupply < 500 || morale < 30) {
		growthFactor *= 0.5;
	}
	int peasantGrowth = static_cast<int>(peasants * growthFactor);
	int merchantGrowth = static_cast<int>(merchants * growthFactor);
	int nobleGrowth = static_cast<int>(nobles * growthFactor * 0.5);

	peasants += peasantGrowth;
	merchants += merchantGrowth;
	nobles += nobleGrowth;


	if (foodSupply < 500) {
		morale -= 20;
		growthRate -= 10;


		int starvationLoss = static_cast<int>((500 - foodSupply) / 100.0 * 0.05 * peasants);
		peasants -= starvationLoss;
		if (peasants < 0) peasants = 0;

		cout << starvationLoss << " peasants died from starvation!" << endl;
	}
	else {
		morale += 5;
		growthRate += 10;
	}

	if (growthRate < 0)
		growthRate = 0;
	else if (growthRate > 200)
		growthRate = 200;

	if (morale < 0)
		morale = 0;
	else if (morale > 100)
		morale = 100;


	int totalPop = getPop();
	foodSupply -= totalPop / 10;
	if (foodSupply < 0)
		foodSupply = 0;
}

void Population::handleRiot() {
	if (morale < 30) {
		//calculate karta hai riot casualties
		double riotFactor = static_cast<double>(rand() % 20 + 10) / 100.0; // 10-29% casualties

		cout << "People are rioting due to low morale !!\n";

		int peasantLosses = static_cast<int>(peasants * riotFactor);
		int merchantLosses = static_cast<int>(merchants * riotFactor);
		int nobleLosses = static_cast<int>(nobles * riotFactor);
		int soldierLosses = static_cast<int>(soldiers * riotFactor * 0.5);

		peasants -= peasantLosses;
		merchants -= merchantLosses;
		nobles -= nobleLosses;
		soldiers -= soldierLosses;


		if (peasants < 0) peasants = 0;
		if (merchants < 0) merchants = 0;
		if (nobles < 0) nobles = 0;
		if (soldiers < 0) soldiers = 0;

		foodSupply -= 200;
		if (foodSupply < 0) foodSupply = 0;

		cout << "Riot casualties: " << peasantLosses + merchantLosses + nobleLosses + soldierLosses << " people\n";
		morale += 10;
		if (morale > 100)
			morale = 100;
	}
	else {
		cout << "No riots this turn, morale is good\n";
	}
}

void Population::startPlague() {
	cout << "PLAGUE ALERT !!\n";


	double plagueFactor = static_cast<double>(rand() % 30 + 20) / 100.0;

	int peasantLosses = static_cast<int>(peasants * plagueFactor);
	int merchantLosses = static_cast<int>(merchants * plagueFactor);
	int nobleLosses = static_cast<int>(nobles * plagueFactor * 0.7);
	int soldierLosses = static_cast<int>(soldiers * plagueFactor);

	peasants -= peasantLosses;
	merchants -= merchantLosses;
	nobles -= nobleLosses;
	soldiers -= soldierLosses;


	if (peasants < 0) peasants = 0;
	if (merchants < 0) merchants = 0;
	if (nobles < 0) nobles = 0;
	if (soldiers < 0) soldiers = 0;

	foodSupply -= 200;
	if (foodSupply < 0) foodSupply = 0;

	cout << "Plague casualties: " << peasantLosses + merchantLosses + nobleLosses + soldierLosses << " people\n";
	morale -= 20;
	if (morale < 0)
		morale = 0;
}

void Population::handleFamine() {
	cout << "FAMINE ALERT !!\n";

	foodSupply = 200;


	int peasantLosses = static_cast<int>(peasants * 0.4);
	int merchantLosses = static_cast<int>(merchants * 0.3);
	int nobleLosses = static_cast<int>(nobles * 0.2);
	int soldierLosses = static_cast<int>(soldiers * 0.3);

	peasants -= peasantLosses;
	merchants -= merchantLosses;
	nobles -= nobleLosses;
	soldiers -= soldierLosses;

	cout << "Famine casualties: " << peasantLosses + merchantLosses + nobleLosses + soldierLosses << " people\n";

	morale -= 20;
	if (morale < 0)
		morale = 0;
}

void Population::displayPop(ostream& console, ostream& file) {
	dualOutput(file, "---------------------------------\n");
	dualOutput(file, "Population Breakdown:\n");
	dualOutput(file, "Peasants: " + to_string(peasants) + "\n");
	dualOutput(file, "Merchants: " + to_string(merchants) + "\n");
	dualOutput(file, "Nobles: " + to_string(nobles) + "\n");
	dualOutput(file, "Soldiers: " + to_string(soldiers) + "\n");
	dualOutput(file, "Food Supply: " + to_string(foodSupply) + "\n");
	dualOutput(file, "Morale: " + to_string(morale) + "\n");
	dualOutput(file, "Growth Rate: " + to_string(growthRate) + "%\n");
	dualOutput(file, "Total Population: " + to_string(getPop()) + "\n");
	dualOutput(file, "----------------------------------\n\n");
}


int Population::getPop() {
	return (peasants + merchants + nobles + soldiers);
}

Population::~Population() {}
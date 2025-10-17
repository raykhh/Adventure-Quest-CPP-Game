#include<iostream>
#include<cstdlib> 
#include "layout.h"
using namespace std;

Bank::Bank() {
	treasury = 23000;
	debt = 0;
}

void Bank::deposit(int amount) {
	if (amount <= 0) {
		cout << "Error: Cannot deposit negative or zero amount.\n";
		return;
	}
	treasury += amount;
	cout << amount << " deposited into treasury. Treasury: " << treasury << endl;
}

void Bank::withdraw(int amount) {
	if (amount <= 0) {
		cout << "Error: Cannot withdraw negative or zero amount.\n";
		return;
	}

	if (amount > treasury) {
		cout << "Error: Cannot withdraw more than available in treasury (" << treasury << ").\n";
		return;
	}

	treasury -= amount;
	cout << amount << " withdrawn from treasury. Remaining: " << treasury << endl;
}

void Bank::displayBank(ostream& console, ostream& file) {
	dualOutput(file, "-------------------------\n");
	dualOutput(file, "Treasury: " + to_string(treasury) + "\n");
	dualOutput(file, "Debt: " + to_string(debt) + "\n");
	dualOutput(file, "Net Worth: " + to_string(treasury - debt) + "\n");
	if (debt > treasury * 2) {
		dualOutput(file, "WARNING: Very high debt level!\n");
	}
	else if (debt > treasury) {
		dualOutput(file, "CAUTION: Debt exceeds treasury.\n");
	}
	else if (debt > 0) {
		dualOutput(file, "NOTE: Debt level manageable.\n");
	}
	else {
		dualOutput(file, "GOOD: No debt outstanding.\n");
	}
	dualOutput(file, "------------------------\n\n");
}

int Bank::getBalance() {
	return treasury;
}

void Bank::takeLoan() {
	int a;
	cout << "Enter the amount of loan you want to take: ";
	cin >> a;

	while (cin.fail() || a <= 0) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Please enter a positive number: ";
		cin >> a;
	}

	int maxLoan = treasury * 3;
	if (a > maxLoan) {
		cout << "Loan denied! Maximum loan available: " << maxLoan << endl;
		return;
	}

	treasury += a;
	debt += a;


	int interest = static_cast<int>(a * 0.1);
	debt += interest;

	cout << "Loan taken of " << a << " with " << interest << " interest.\n";
	cout << "Total debt: " << debt << endl;
}

void Bank::repayLoan() {
	if (debt <= 0) {
		cout << "You have no debt to repay.\n";
		return;
	}

	int a;
	cout << "How much of the loan do you wish to pay back (current debt: " << debt << "): ";
	cin >> a;

	while (cin.fail() || a <= 0) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Please enter a positive number: ";
		cin >> a;
	}

	if (a > debt) {
		cout << "You're repaying more than you owe. Adjusting to " << debt << endl;
		a = debt;
	}

	if (treasury < a) {
		cout << "Not enough money to pay back desired amount of loan.\n";
		cout << "Maximum you can repay: " << treasury << endl;
	}
	else {
		cout << "Loan payment of " << a << " processed!\n";
		treasury -= a;
		debt -= a;
		cout << "Remaining debt: " << debt << endl;
	}
}

void Bank::fraud() {
	if (treasury <= 0) {
		cout << "No money in treasury to steal.\n";
		return;
	}


	int penalty = static_cast<int>(treasury * (10 + rand() % 20) / 100.0);
	treasury -= penalty;

	cout << "Corruption and fraud causes treasury loss (oh no!) of: " << penalty << endl;
	cout << "Remaining treasury: " << treasury << endl;
}

void Bank::checkEcon(Population* pop) {
	if (pop == nullptr) {
		cout << "Error: Population data unavailable for economic assessment.\n";
		return;
	}

	if (debt > treasury * 2) {
		cout << "Country's debt is too high !! Economic Collapse...\n";
		pop->morale -= 15;
		if (pop->morale < 0)
			pop->morale = 0;


		int debtReduction = static_cast<int>(debt * 0.3);
		treasury = static_cast<int>(treasury * 0.5);

		cout << "Economic collapse! Treasury reduced to " << treasury << endl;
		cout << "Creditors forgave " << debtReduction << " of debt. Remaining debt: " << debt << endl;
	}
	else {
		cout << "Economy is stable as of now...\n";


		if (debt > 0) {
			int interest = static_cast<int>(debt * 0.05);
			debt += interest;
			cout << interest << " interest added to debt. New debt: " << debt << endl;
		}
	}
}
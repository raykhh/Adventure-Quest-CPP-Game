#include <iostream>
#include <string>
#include <fstream>
using namespace std;

#define MAX_ARMY 100
#define MAX_SIZE 10
const int thres = 10;

class Player;
class Population;
class Map;
class Kingdom;
class Army;
class Bank;
class Politics;
class Market;
class Soldier;
class Resources;

class Game {
public:
	Player* pps[2];
	/*Map* gameMap;*/
	int turnCount;
	Game();

	void startGame();
	void nextTurn();
	void saveGame();
	void loadGame();
	void displayStatus();

	~Game();
};

class Player {
public:
	Kingdom* kingdom;
	string name;
	bool isAlive;
	string message;
	string received;
	Player();

	Player(Kingdom* k, string b);
	void inputPlayerInfo();
	void takeTurn(Player* opp);
	Kingdom* getKingdom();
	bool getIsAlive();
	void setIsAlive(bool status);
	void displayPlayer();
	void SendMessage();
	void OpenMessage();
	void ReplyMessage();
	void dualOutput(ostream& file, const string& text) {}

	/*~Player();*/
};

class Kingdom {
public:
	Population* population;
	Army* army;        // Military units (template army)
	Politics* politics;         // Governance system
	Bank* bank;                 // Treasury
	Market* markets;             // Economy for trading
	Resources* resources;       // Stored natural goods

	Kingdom();

	/*Army* getArmy();*/
	Population* getPopulation();
	Bank* getBank();
	Politics* getPolitics();
	Market* getMarket();
	Resources* getResources();
	void displayKingdom();

	~Kingdom();
};

class Population {
public:
	int peasants;
	int merchants;
	int nobles;
	int soldiers;
	int foodSupply;
	int morale;
	int growthRate;

	Population();

	void updatePop();
	void handleRiot();
	void startPlague();
	void handleFamine();
	int getPop();
	void displayPop(ostream& console, ostream& file);

	~Population();
};

class Soldier {
protected:
	int health;
	int strength;
	int experience;
public:
	Soldier();

	void train();
	void takeDamage(int dmg);
	void dealDamage(Soldier* opp) const;
	bool isAlive() const;
	void displaySoldier(ostream& console, ostream& file) const;
	int getStrength() const;
	int getHealth() const;
	int getExp() const;

	~Soldier();
};

class Army : public Soldier {
private:
	Soldier** soldiers;
	int capacity;
	int count;
public:
	Army();

	void addSoldier();
	void trainArmy();
	void displayArmy(ostream& console, ostream& file) const;
	void attackSimulation();
	int getSoldierCount() const;

	~Army();
};

class Leader {
protected:
	string name;
	int suppRating;
	Kingdom* kk;
public:
	Leader();

	void inputLeader();
	void eleccy();
	virtual void govern();
	/* void displayLeader();*/
	virtual ~Leader();
};

class King : public Leader {
public:
	int popularity;
	int wealth;

	King();
	void die();
	void collectTaxes();
	void govern();
	void displayLeader() const;
	~King();
};

class Commander : public Leader {
public:
	int skillLevel;
	double moraleBoost;
	double corruption;

	Commander();
	void govern();           // Commanders boost army morale
	void leadArmy();
	void die();
	void trainSoldiers(int a);
	void getBribed(double a);
	void displayLeader() const;
	/*~Commander();*/
};
class MerchantGuildLeader : public Leader {
public:
	double tradeInfluence;
	double trustLevel;

	MerchantGuildLeader();
	void govern();
	void negotiateTrade();
	void setFairPrices();
	void displayLeader();
};
class Politics : public Leader {
public:
	Leader* currentLeader;
	int corruptionLevel;

	Politics();

	void electLeader(int type);       // 1 = King, 2 = Commander, 3 = Merchant Guild Leader
	void handleBribery();
	void displayPolitics(ostream& console, ostream& file);
	void applyPolicies();
	void coup();
	void manageGov();

	~Politics();
};

class Bank {
public:
	int treasury;     // Current gold
	int debt;         // Owed money

	Bank();

	void deposit(int amount);
	void withdraw(int amount);
	void displayBank(ostream& console, ostream& file);
	int getBalance();
	void takeLoan();
	void repayLoan();
	void fraud();
	void checkEcon(Population*);
};

class Market {
private:
	int itemPrices[5];    // Index: 0 = food, 1 = wood, etc.
public:
	Market();

	void updatePrices();
	int getPrice(int index);
	void buyItems(Bank*, Resources*);
	void applyGuildPressure();
	void displayMarket(ostream& console, ostream& file);
	void marketCrash();
};

class Resources {
private:
	int wood;
	int entertainment;
	int food;
	int tech;
	int gold;
public:
	friend class Market;
	Resources();

	void addResources(const char* type, int amount);
	void consumeResources(const char* type, int amount, Population*);
	void displayResources(ostream& console, ostream& file);
	void checkShortage();
	void distributeRations(Population*);
	int getResource(const char* type);
};
class Communicate : public Player, public Leader {
public:
	string message;
	string received;
	Communicate() {
		message = " ";
		received = " ";
	}
	void SendMessage();
	void OpenMessage();
};
inline void dualOutput(ostream& file, const string& text) {
	cout << text;
	file << text;
}



#pragma once

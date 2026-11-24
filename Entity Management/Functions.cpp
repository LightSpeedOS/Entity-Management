#include "Functions.h"

static vector<string> availableNames = {
		"Olivia",
		"Noah",
		"Luca",
		"Freya",
		"Ivy",
		"Leo",
		"Arthur",
		"George",
		"Freddie",
		"Poppy" };

int returnNumber(int min, int max) 
{
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dis(min, max);
	return dis(gen);
}

string returnBotName()
{
	if (availableNames.size() == 0)
	{
		clear();
		cout << "[!] Maximum Bots Has Been Reached" << endl;
		pause();
		return "";
	}

	int random = returnNumber(0, availableNames.size() - 1);

	const string name = availableNames[random];
	availableNames.erase(availableNames.begin() + random);
	
	return name;
}

void printTargetInfo(Entity* currentTarget)
{
	cout << "Current Target: " << currentTarget->getName()
		<< " (" << ((currentTarget->getHealth() >= 50 ? green : red)) << currentTarget->getHealth() << reset
		<< ")" << " | ID: " << currentTarget->getID() << endl;
}

void printMenu(Entity* currentTarget)
{
	clear();

	cout << "========== ENTITY MANAGER ==========" << endl;
	space();

	if (currentTarget != nullptr)
		printTargetInfo(currentTarget);

	else cout << "Current Target: None" << endl;
	space();

	cout << "[1] Spawn Entity" << endl;
	cout << "[2] List Entities" << endl;
	cout << "[3] Find Entity" << endl;
	cout << "[4] Select Target" << endl;
	cout << "[5] Damage Target" << endl;
	cout << "[6] Heal Target" << endl;
	cout << "[7] Delete Target" << endl;
	cout << "[8] Exit" << endl;
	space();
}

void printTeam(const Entity& e)
{
	switch (e.getTeam())
	{
	case Team::Cops:
		cout << "Cops";
		break;

	case Team::Criminals:
		cout << "Criminals";
		break;
	}
}

void recycleName(const string& name)
{
	availableNames.push_back(name);
}
#include "Entity.h"

Team teamCount(const vector<Entity>& entities)
{
	int team1Count = 0;
	int team2Count = 0;

	for (const Entity& e : entities)
	{
		if (e.getTeam() == Team::Cops)
		{
			team1Count++;
		}
		
		else
		{
			team2Count++;
		}
	}

	if (team1Count > team2Count) return Team::Criminals;
	else if (team1Count < team2Count) return Team::Cops;
	else return static_cast<Team>(returnNumber(1, 2));
}

int identityCheck(const vector<Entity>& entities)
{
	int ID;
	bool isDupe;

	do
	{
		ID = returnNumber(100, 999);
		isDupe = false;

		for (const Entity& e : entities)
		{
			if (ID == e.getID())
			{
				isDupe = true;
				break;
			}
		}

	} while (isDupe);

	return ID;
}

void setUpEntity(vector<Entity>& entities)
{
	clear();

	const string name = returnBotName();
	const int health = returnNumber(1, 100);
	const int ID = identityCheck(entities);
	const Team team = teamCount(entities);
	const float posX = static_cast<float>(returnNumber(200, 2500));
	const float posY = static_cast<float>(returnNumber(1000, 1200));

	if (name.empty())
	{
		cout << "[!] Maximum Players Have Been Reached" << endl;
		pause();
		return;
	}

	entities.emplace_back(name, health, ID, team, posX, posY);

	cout << "[+] Successfully Spawned " << name << "!" << endl;

	getKey();
}

void listEntities(const vector<Entity>& entities)
{
	clear();

	if (entities.empty())
	{
		cout << "[!] No Players Have Been Spawned in" << endl;
		pause();
		return;
	}

	cout << left
		<< setw(18) << "NAME"
		<< setw(10) << "HEALTH"
		<< setw(10) << "ID"
		<< setw(15) << "TEAM"
		<< setw(10) << "X"
		<< setw(10) << "Y"
		<< endl;

	for (const Entity& e : entities)
	{
		cout << left << setw(18) << e.getName();

		cout << ((e.getHealth() >= 50) ? green : red)
			<< setw(10) << e.getHealth() << reset;

		cout << setw(10) << e.getID();

		cout << setw(15)
			<< (e.getTeam() == Team::Cops ? "Cops" : "Criminals");

		cout << setw(10) << e.getPosX();
		cout << setw(10) << e.getPosY() << endl;

		cout << "-------------------------------------------------------------------" << endl;
	}

	getKey();
}

void findEntity(const vector<Entity>& entities)
{
	clear();

	if (entities.empty())
	{
		cout << "[!] Currently No Players" << endl;
		return;
	}

	while (true)
	{
		const Entity* found = nullptr;
		int ID;

		cout << "ID: ";
		cin >> ID;

		if (input())
		{
			continue;
		}

		for (const Entity& e : entities)
		{
			if (ID == e.getID())
			{
				found = &e;
			}
		}

		if (found == nullptr)
		{
			cout << "[!] Entity Not Found" << endl;
			pause();
			return;
		}
		else
		{
			cout << "Found: " << found->getName() << " | ID: " << found->getID() << endl;
			getKey();
			return;
		}
	}
}

Entity* findTarget(vector<Entity>& entities)
{
	Entity* target = nullptr;

	if (entities.empty())
	{
		cout << "[!] Currently No Players" << endl;
		return nullptr;
	}

	const int random = returnNumber(0, entities.size() - 1);	
}
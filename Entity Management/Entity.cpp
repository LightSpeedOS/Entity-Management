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

	int ID = returnNumber(100, 999);

	for (const Entity& e : entities)
	{
		while (e.getID() == ID)
		{
			ID = returnNumber(100, 999);
		}
	}

	return ID;
}

void setUpEntity(vector<Entity>& entities)
{
	auto name = returnBotName();
	int health = returnNumber(1, 100);
	int ID = identityCheck(entities);
	Team team = teamCount(entities);
	float posX = static_cast<float>(returnNumber(200, 2500));
	float posY = static_cast<float>(returnNumber(1000, 1200));

	entities.emplace_back(name, health, ID, team, posX, posY);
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
		cout << (e.getHealth() > 50 ? green : red) << setw(10) << e.getHealth();
		cout << setw(10) << e.getID();
		cout << setw(15); printTeam(e);
		cout << setw(10) << e.getPosX();
		cout << setw(10) << e.getPosY()
			<< endl;
		cout << "-----------------------" << endl;
	}
	getKey();
}
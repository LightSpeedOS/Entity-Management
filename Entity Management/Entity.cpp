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
		pause();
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
				break;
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
			space();
			cout << "Found: " << found->getName() << " | ID: " << found->getID() << endl;
			getKey();
			return;
		}
	}
}

Entity* findTarget(vector<Entity>& entities)
{
	clear();

	Entity* target = nullptr;

	if (entities.empty())
	{
		cout << "[!] Currently No Players" << endl;
		pause();
		return nullptr;
	}

	const int random = returnNumber(0, entities.size() - 1);	

	target = &entities[random];
	
	cout << "[+] Target Selected: " << target->getName() << " | Health: " << target->getHealth() << " | ID: " << target->getID() << endl;
	getKey();
	return target;
}

std::pair<int, int> damageEntity(Entity* target, int dmg)
{
	if (target == nullptr)
		return { 0, 0 };

	int health = target->getHealth();
	const int oldHealth = health;

	health -= dmg;

	if (health < 0) health = 0;

	target->setHealth(health);

	const int actualDamage = oldHealth - health;

	return { health, actualDamage };
}

void applyDamage(Entity* target, int dmg)
{
	clear();

	auto [health, damage] = damageEntity(target, dmg);

	if (target == nullptr)
	{
		cout << "[!] Currently No Target" << endl;
		pause();
		return;
	}

	cout << target->getName() << "'s Health: " << (health + damage) << " -> " << health << " (" << red << "-" << damage << reset << ")" << endl;
	getKey();
}

std::pair <int, int> healEntity(Entity* target, int healAmount)
{
	
	if (target == nullptr)
		return { 0, 0 };

	int health = target->getHealth();
	const int healthSnapshot = health;

	health += healAmount;

	if (health > 100) health = 100;

	target->setHealth(health);

	return { health, healthSnapshot };
}

void applyHealth(Entity* target, int healAmount)
{
	clear();

	if (target == nullptr)
	{
		cout << "[!] Currently No Target" << endl;
		pause();
		return;
	}

	auto [health, healthSnapshot] = healEntity(target, healAmount);

	cout << target->getName() << "'s Health: " << healthSnapshot << " -> " << health << " (" << green << "+" << (health - healthSnapshot) << reset << ")" << endl;
	getKey();
}


void deleteTarget(Entity*& target, vector<Entity>& entities)
{
	clear();

	if (target == nullptr)
	{
		cout << "[!] Currently No Target" << endl;
		pause();
		return;
	}

	int index = -1;
	const string name = target->getName();

		for (int i = 0; i < entities.size(); i++)
		{
			if (target == &entities[i])
			{
				index = i;
				break;
			}
		}

		if (index == -1)
		{
			cout << "[!] Entity Not Found" << endl;
			pause();
			return;
		}

		entities.erase(entities.begin() + index);

		target = nullptr;

		recycleName(name);

		cout << "[+] Successfully Removed Target: " << name << endl;
		getKey();
}
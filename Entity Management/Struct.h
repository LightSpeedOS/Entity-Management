#pragma once
#include <string>

enum mainMenu
{
	SpawnOpt = 1,
	ListOpt,
	FindOpt,
	TargetOpt,
	DamageOpt,
	HealOpt,
	DeleteOpt,
	Exit,

};

struct Vec2
{
	float x, y;
};

enum class Team
{
	Cops = 1,    // 1
	Criminals   // 2
};

class Entity
{
private:
	std::string name;
	int health;
	int ID;
	Team team;
	Vec2 position;
public:

	Entity(const std::string& n, int h, int id, Team t, float posX, float posY)
	{
		name = n;
		health = h;
		ID = id;
		team = t;
		position.x = posX;
		position.y = posY;
	}

	std::pair<int, int> damageEntity(Entity& target, int dmg)
	{
		target.health -= dmg;

		if (target.health < 0) target.health = 0;

		return { target.health, dmg };
	}

	std::string getName() const
	{
		return name;
	}

	int getHealth() const
	{
		return health;
	}

	int getID() const
	{
		return ID;
	}

	Team getTeam() const
	{
		return team;
	}

	float getPosX() const
	{
		return position.x;
	}

	float getPosY() const

	{
		return position.y;
	}

	
};
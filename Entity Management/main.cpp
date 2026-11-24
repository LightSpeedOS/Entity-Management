#include <LightLib.h>
#include "Functions.h"
#include "Entity.h"
#include "Struct.h"

auto main() -> int
{
	vector<Entity> entities;
	entities.reserve(10);

	Entity* currentTarget = nullptr;

	while (true)
	{
		printMenu(currentTarget);

		cout << "Select: ";
		int mainOption;
		cin >> mainOption;

		if (input())
		{
			continue;
		}

		switch (mainOption)
		{
		case SpawnOpt:
			setUpEntity(entities);
			break;

		case ListOpt:
			listEntities(entities);
			break;

		case FindOpt:
			findEntity(entities);
			break;

		case TargetOpt:
			currentTarget = findTarget(entities);
			break;

		case DamageOpt:
			applyDamage(currentTarget, returnNumber(5, 100));
			break;

		case HealOpt:
			applyHealth(currentTarget, returnNumber(1, 100));
			break;

		case DeleteOpt:
			deleteTarget(currentTarget, entities);
			break;

		case Exit:
			return 0;

		default:
			invalid();
			break;
		}
	}

}
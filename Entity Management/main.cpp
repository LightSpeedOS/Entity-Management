#include <LightLib.h>
#include "Functions.h"
#include "Entity.h"
#include "Struct.h"

auto main() -> int
{
	vector<Entity> entities;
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

			break;

		case DamageOpt:

			break;

		case HealOpt:

			break;

		case DeleteOpt:

			break;

		case Exit:

			return 0;
		}
	}

}
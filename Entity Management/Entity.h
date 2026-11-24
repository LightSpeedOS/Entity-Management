#pragma once
#include "Struct.h"
#include "Functions.h"
#include <iostream>
#include <vector>

using namespace std;

Team teamCount(const vector<Entity>& entities);

int identityCheck(const vector<Entity>& entities);

void setUpEntity(vector<Entity>& entities);

void listEntities(const vector<Entity>& entities);

void findEntity(const vector<Entity>& entities);

Entity* findTarget(vector<Entity>& entities);

std::pair<int, int> damageEntity(Entity* target, int dmg);

void applyDamage(Entity* target, int dmg);

std::pair <int, int> healEntity(Entity* target, int healAmount);

void applyHealth(Entity* target, int healAmount);

void deleteTarget(Entity*& e, vector<Entity>& entities);
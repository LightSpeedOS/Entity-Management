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

void findEntity(vector<Entity>& entities);

Entity* findTarget(vector<Entity>& entities);

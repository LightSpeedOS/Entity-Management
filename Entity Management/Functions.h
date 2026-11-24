#pragma once
#include "Struct.h"
#include <LightLib.h>
#include <random>

using namespace std;

int returnNumber(int min, int max);

string returnBotName(); // for bot spawn

void printTargetInfo(const Entity* currentTarget);

void printMenu(const Entity* currentTarget);

void printTeam(const Entity& e);

void recycleName(const string& name);

#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;
const int SIZE = 4;

const int MAX_HP = 0;
const int MAX_MP = 1;
const int ATK = 2;
const int DEF = 3;

enum eJob
{
	eWarrior,
	eMage,
	eRouge,
	eArcher
};

static string jobs[4] = { "Warrior", "Mage", "Rouge", "Archer" };

struct Item
{
    string name;
    int price;

    void printInfo() const
    {
        cout << name << "(" << price << "G)\n";
    }
};

enum eMonster
{
    eSlime,
    eGoblin,
    eOrc,
    eDragon
};

static unordered_map<string, int> shopItemTable=
{
    {"HPPotion", 20}, 
    {"MPPotion", 20}
};

static Item dropTable[4][4] =
{
    {{"Herb", 50}, {"Clear Water", 50}, {"Berry", 50}, {"Slime Jelly", 50}},
    {{"Herb", 50}, {"Clear Water", 50}, {"Berry", 50}, {"Goblin ear", 50}},
    {{"Herb", 50}, {"Clear Water", 50}, {"Berry", 50}, {"Orc finger", 100}},
    {{"Herb", 50}, {"Clear Water", 50}, {"Berry", 50}, {"Dragon horn", 1000}}
};

static int dropMony[4] =
{
    50, 100, 500, 1000
};


static int dropEXP[4] =
{
    50, 100, 500, 1000
};

static eMonster monsterSpawn[4] =
{
    eSlime, 
    eGoblin,
    eOrc,
    eDragon
};

static bool stageCleared[4] = 
{
    false,
    false,
    false,
    false
};

struct PotionRecipe
{
    string recipeName;

    string igd1;
    int igd1Count;

    string igd2;
    int igd2Count;
};

const int RECIPE_COUNT = 2;

static PotionRecipe potionRecipes[2] =
{
    {"HPPotion", "Herb", 1, "Clear Water", 1},
    {"MPPotion", "Herb", 1, "Berry", 1},
};


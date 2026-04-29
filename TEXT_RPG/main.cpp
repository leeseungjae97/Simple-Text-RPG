#include "pch.h"
#include "Player.h"
#include "Monster.h"
#include "Warrior.h"
#include "Magician.h"
#include "Thief.h"
#include "Archer.h"
#include "Slime.h"
#include "Goblin.h"
#include "Orc.h"
#include "Dragon.h"
#include "Inventory.h"
#include "main.h"
#include <limits>
bool isGameStart = false;
int maxDungeon = 4;
vector<Monster*> monsterPool;
int ReadInt()
{
	int value;
	while (!(cin >> value))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Please enter a number: ";
	}
	return value;
}

Inventory<Item> inventory;
int gold = 9999;

unordered_map<string, int> potionStock_;
vector<PotionRecipe> recipe;

void WaitForEnter()
{
	cout << "\nPress Enter to continue...";
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}

void MakeDataPool()
{
	for (int i = 0; i < 5; ++i)
	{
		inventory.AddItem({ "Herb", 50 });
		inventory.AddItem({ "Clear Water", 50 });
		inventory.AddItem({ "Berry", 50 });
	}
	potionStock_["HPPotion"] = 3;
	potionStock_["MPPotion"] = 3;
	inventory.Resize(10);

	for (int i = 0; i < RECIPE_COUNT; ++i)
	{
		recipe.push_back(potionRecipes[i]);
	}
	for (int i = 0; i < maxDungeon; ++i)
	{
		eMonster type = monsterSpawn[i];
		if(type == eSlime)
			monsterPool.push_back(new Slime());
		else if(type == eGoblin)
			monsterPool.push_back(new Goblin());
		else if (type == eOrc)
			monsterPool.push_back(new Orc());
		else
			monsterPool.push_back(new Dragon());
	}
}
void PrintOutline()
{
	cout << "===========================================\n";
}
void PrintStatus(Player* player)
{
	PrintOutline();
	cout << player->GetName() << "'s Stats\n";
	PrintOutline();
	cout << "MAX HP : " << player->Get(MAX_HP) << "   " << "MAX MP: " << player->Get(MAX_MP) << '\n';
	cout << "Attack : " << player->Get(ATK) << "   " << "Defense: " << player->Get(DEF) << '\n';
	PrintOutline();
	WaitForEnter();
}
void PrintStatus(Player& player)
{
	PrintOutline();
	cout << player.GetName() << "'s Stats\n";
	PrintOutline();
	cout << "MAX HP : " << player.Get(MAX_HP) << "   " << "MAX MP: " << player.Get(MAX_MP) << '\n';
	cout << "Attack : " << player.Get(ATK) << "   " << "Defense: " << player.Get(DEF) << '\n';
	PrintOutline();
	WaitForEnter();
}
void InputStat(string statName1, string statName2, int& a, int& b)
{
	cout << "Enter " << statName1 << " and " << statName2 << ": ";
	while (cin >> a >> b)
	{
		if (a > 50 && b > 50)
			break;
		else
			cout << statName1 << " or " << statName2 << " is too low. Try again.\n";
		cout << "Enter " << statName1 << " and " << statName2 << ": ";
	}
}
void StatusMenu(Player& player)
{
	PrintOutline();
	cout << "< Character Upgrade > \n";
	cout << "1. MAX HP UP    2. MAX MP UP    3. Attack x2\n";
	cout << "4. Defense x2  5. Show Status\n";
	PrintOutline();
	cout << "Choose: ";
	int ch;
	ch = ReadInt();
	switch (ch)
	{
	case 0:
	{
		cout << "Starting the game!\n";
		isGameStart = true;
		return;
	}
	break;
	case 1:
	{
		player.Add(MAX_HP, 20);
		cout << "* MAX HP increased 20. \n";
		cout << player.Get(MAX_HP) - 20 << " -> " << player.Get(MAX_HP) << "\n";
	}
	break;
	case 2:
	{
		player.Add(MAX_MP, 20);
		cout << "* MAX MP increased 20. \n";
		cout << player.Get(MAX_MP) - 20 << " -> " << player.Get(MAX_MP) << "\n";
	}
	break;
	case 3:
	{
		player.Mul(ATK, 2);
		cout << "* Attack increased double.\n";
	}
	break;
	case 4:
	{
		player.Mul(DEF, 2);
		cout << "* Defense increased double.\n";
	}
	break;
	case 5:
	{
		PrintStatus(player);
	}
	break;
	}
}
void GetJob(string name, int* stat, Player** player)
{
	cout << "< Job Selection > \n";
	cout << name << ", choose your job!\n";
	cout << "1. Warrior   2. Mage   3. Rogue   4. Archer\n";
	int ch;
	cout << "Choose : ";
	ch = ReadInt();
	switch (ch)
	{
	case 1:
	{
		cout << "* You became a Warrior! (DEF +10, ATK +10, HP +10)\n";
		(*player) = new Warrior(name, stat);
	}
	break;
	case 2:
	{
		cout << "* You became a Mage! (HP +30)\n";
		cout << "* Fires a fireball!\n";
		(*player) = new Magician(name, stat);
	}
	break;
	case 3:
	{
		cout << "* You became a Rouge! (ATK +20, HP +10)\n";
		(*player) = new Thief(name, stat);
	}
	break;
	case 4:
	{
		cout << "* You became a Archer! (ATK +20, DEF +5, HP +5)\n";
		(*player) = new Archer(name, stat);
	}
	break;
	}
}
void Battle(Player* player, Monster* monster)
{
	if (nullptr == player || nullptr == monster)
		return;
	system("cls");
	if (monster->GetType() == eDragon)
	{
		cout << "!!WARNING!!\n";
		cout << "Boss Dragon appears!\n";
	}
	else
		cout << "[ Battle Start! ]\n";
	cout << player->GetName() << "(" << player->GetJobName() << ") vs " << monster->GetName() << "\n\n";
	bool bVictory = false;
	while (player->GetHP() > 0 && monster->GetHP() > 0)
	{
		cout << "--- Player Turn ---\n";
		cout << "Player HP : " << player->GetHP() << '\n';
		cout << monster->GetName() << " HP : " << monster->GetHP() << '\n';
		int ch;
		cout << "1. Attack\n2. Use Item\n";
		cout << "Choose: ";
		ch = ReadInt();
		system("cls");
		if (ch == 1)
		{
			player->attack(monster);
			cout << '\n';
		}
		else
		{
			cout << "[Inventory]\n";
			cout << "1. HP Potion (x"<< player->GetHPPC()<<")\n";
			cout << "2. MP Potion (x" << player->GetMPPC() << ")\n";
			cout << "Choose item : ";
			ch = ReadInt();
			if (ch == 1)
				player->UseHPP();
			else
				player->UseMPP();
		}
		if (monster->GetHP() <= 0)
		{
			if (monster->GetType() == eDragon)
			{
				cout << "Dragon defeated!\n";
				cout << "=== GAME CLEAR! ===\n";
				isGameStart = false;
				break;
			}
			else
			{
				int ran = rand() % 4;
				stageCleared[monster->GetType()] = true;
				Item item = dropTable[monster->GetType()][ran];
				inventory.AddItem(item);
				gold += dropMony[monster->GetType()];
				cout << "★ Victory!\n";
				cout << " -> Got: " << item.name << "\n";
				cout << " -> Got: EXP +" << dropEXP[monster->GetType()] << " (" << player->GetExp() << '/' << player->GetMaxExp() << ")\n";
				cout << " -> Got: " << dropMony[monster->GetType()] << "G\n";
				cout << " (Will be saved to inventory in the next STEP)\n";
				bool bLevelUp = player->AddExp(dropEXP[monster->GetType()]);
				if (bLevelUp)
				{
					StatusMenu(*player);
				}
			}
			WaitForEnter();
			break;
		}
		cout << "--- Monster Turn ---\n";
		monster->attack(player);
		if (player->GetHP() <= 0)
		{
			cout << "=== GAME OVER! ===\n";
			WaitForEnter();
			break;
		}
		cout << '\n';
	}
	monster->Restore();
	player->Restore();
}
void EnterDungeon(Player* player)
{
	cout << "[Dungeon Floor 1]\n";
	int cnt = 0;
	for (int i = 0; i < 4; ++i)
	{
		Monster* monster = monsterPool[i];
		if (nullptr != monster)
		{
			if (i == 3)
			{
				if (cnt < 3)
				{
					cout << "★ Boss Room LOCKED, clear all previous rooms!\n";
					continue;
				}
				else
					cout << "★ Boss";
			}
			cout << "Room " << i + 1 << ": " << monster->GetName() << "(HP " << monster->GetHP() << ", Attack " << monster->GetATK() << ")";
			if (stageCleared[i])
			{
				cout << "-> Clear!\n";
				cnt++;
			}
			else
				cout << '\n';
		}
	}
	int ch;
	while (true)
	{
		cout << "Choose: ";
		ch = ReadInt();
		if (ch == 4 && cnt < 3)
		{
			cout << "You need to clear all the previous rooms to fight Dragons.\n";
			continue;
		}
		Battle(player, monsterPool[ch - 1]);
		break;
	}
}
void ShowInventory(Player* player)
{
	cout << "[ Potion ]\n";
	cout << "HPPotion x" << player->GetHPPC() << '\n';
	cout << "MPPotion x" << player->GetMPPC() << '\n';
	cout << "========\n";
	if (inventory.empty())
	{
		cout << "inventory is empty\n";
		WaitForEnter();
		return;
	}
	cout << "[ Inventory (" << inventory.GetSize() << "/" << inventory.GetCapacity() << ") ]\n";
	inventory.PrintAllItems();
	WaitForEnter();
}
void ShowAllRecipes()
{
	if (recipe.empty())
	{
		cout << "No recipes";
		return;
	}
	for (int i = 0; i < recipe.size(); ++i)
	{
		cout << recipe[i].recipeName << " (" << recipe[i].igd1 << " x" << recipe[i].igd1Count;
		cout << ", " << recipe[i].igd2 << " x" << recipe[i].igd2Count << ")\n";
	}
	cout << "Found " << recipe.size() << " recipes.\n";
}
bool SearchByName(string name)
{
	if (recipe.empty())
	{
		cout << "No recipes";
		return false;
	}
	for (int i = 0; i < recipe.size(); ++i)
	{
		if (recipe[i].recipeName == name)
		{
			cout << recipe[i].recipeName << " (" << recipe[i].igd1 << " x" << recipe[i].igd1Count;
			cout << ", " << recipe[i].igd2 << " x" << recipe[i].igd2Count << ")\n";
			return true;
		}
	}
	cout << "Not Found\n";
	return false;
}
PotionRecipe GetRecipeByName(string name)
{
	if (recipe.empty())
	{
		cout << "There is no recipe.";
		return {"", "", -1, "", -1};
	}
	for (int i = 0; i < recipe.size(); ++i)
	{
		if (recipe[i].recipeName == name)
			return recipe[i];
	}
	cout << "There is no recipe.\n";
	return { "", "", -1, "", -1 };
}

void SearchByIngredient(string ingredient)
{
	if (recipe.empty())
	{
		cout << "There is no recipe.";
		return;
	}
	int cnt = 0;
	for (int i = 0; i < recipe.size(); ++i)
	{
		if (recipe[i].igd1 == ingredient || recipe[i].igd2 == ingredient)
		{
			cout << recipe[i].recipeName << " (" << recipe[i].igd1 << " x" << recipe[i].igd1Count;
			cout << ", " << recipe[i].igd2 << " x" << recipe[i].igd2Count << ")\n";
			cnt++;
		}
	}
	if (cnt == 0)
	{
		cout << "There is no recipe.\n";
		return;
	}
	cout << "Found " << cnt << " recipes.\n";
}

void DispensePotion(string name, Player* player)
{
	if(potionStock_[name] == 0)
		cout << "-> Dispense failed: out of stock!";
	else
	{
		potionStock_[name]--;
		cout << "-> Dispense "<< name <<" (stock: " << potionStock_[name] <<")\n";
		if (name == "HPPotion")
			player->AddHPPC(1);
		else if (name == "MPPotion")
			player->AddMPPC(1);
		gold -= shopItemTable[name];
	}
}

void ReturnPotion(string name)
{
	if (potionStock_[name] == 3)
	{
		return;
	}
	potionStock_[name]++;
	cout << "-> Return empty bottle (stock: "<< potionStock_[name] <<")\n";
}
void GetStock(string name)
{
	cout << "-> " << name << " (stock: " << potionStock_[name] << ")\n";
}

void MakePotion(string name, Player* player)
{
	PotionRecipe recipe = GetRecipeByName(name);
	if (recipe.igd1Count == -1 && recipe.igd2Count == -1)
	{
		cout << "There is no recipe.\n";
		return;
	}
	if (inventory.UseItem(recipe.igd1, recipe.igd1Count)
     && inventory.UseItem(recipe.igd2, recipe.igd2Count))
	{
		cout << name << " has been created\n";
		cout << "Total " << name << " x";
		if (name == "HPPotion")
		{
			player->AddHPPC(1);
			cout << player->GetHPPC() << "\n";
		}
		else if (name == "MPPotion")
		{
			player->AddMPPC(1);
			cout << player->GetMPPC() << "\n";
		}
	}
	else
	{
		cout << "[Failed] Lack of Ingredient!\n";
	}
}

void BuyPotion(Player* player)
{
	auto it = potionStock_.begin();
	while (it != potionStock_.end())
	{
		cout << (*it).first << " (" << (*it).second << "G)\n";
		it++;
	}
	cout << '\n';
	string name;
	while (true)
	{
		cout << "Gold: " << gold <<'\n';
		cout << "Item Name to Buy(Exit, entering exit): ";
		cin >> name;
		if (name == "exit")
			return;
		cout << '\n';
		if (gold < shopItemTable[name])
		{
			cout << "Not enough gold\n";
			continue;
		}
		DispensePotion(name, player);
		cout << "Total " << name << ": x" << (name == "HPPotion" ? player->GetHPPC() : player->GetMPPC()) << '\n';
	}
}

void PotionShop(Player* player)
{
	cout << "=== Potion Shop ===\n";
	cout << "1. Show all recipes\n";
	cout << "2. Search by potion name\n";
	cout << "3. Search by ingredient\n";
	cout << "4. Make Potion\n";
	cout << "5. Buy Potion\n";
	cout << "0. Go back\n\n";
	int ch;
	while (true)
	{
		cout << "Choose: ";
		ch = ReadInt();
		if (ch == 1)
		{
			ShowAllRecipes();
		}
		else if (ch == 2)
		{
			string name;
			cout << "Search potion name :";
			cin >> name;
			SearchByName(name);
		}
		else if (ch == 3)
		{
			cout << "Search ingredient : ";
			string name;
			cin >> name;
			SearchByIngredient(name);
		}
		else if (ch == 4)
		{
			cout << "Enter the name of the potion to make: ";
			string name;
			cin >> name;
			MakePotion(name, player);
		}
		else if (ch == 5)
		{
			BuyPotion(player);
		}
		else
			return;
		cout << '\n';
	}	
}

void MainMenu(Player* player)
{
	while (true)
	{
		cout << '\n';
		cout << "=== Main Menu ===\n";
		cout << "1. Enter Dungeon\n";
		cout << "2. Check Inventory\n";
		cout << "3. Potion Shop\n";
		cout << "4. Player Status\n";
		cout << "0. Quit\n";
		int ch;
		cout << "Choose: ";
		ch = ReadInt();
		if (ch == 1)
		{
			EnterDungeon(player);
		}
		else if (ch == 2)
		{
			ShowInventory(player);
		}
		else if (ch == 3)
		{
			PotionShop(player);
		}
		else if (ch == 4)
		{
			PrintStatus(player);
		}
		else
		{
			cout << "Quit Game\n";
			return;
		}
		cout << '\n';
		if (!isGameStart)
			return;
		system("cls");
	}
}

void Game()
{
	PrintOutline();
	cout << " [Dungeon Escape Text RPG]\n";
	PrintOutline();
	cout << "Enter your hero's name:";
	string name;
	cin >> name;
	int stat[4] = { 0, };
	InputStat("HP", "MP", stat[0], stat[1]);
	InputStat("Attack", "Defense", stat[2], stat[3]);
	cout << '\n';
	Player* player = nullptr;
	GetJob(name, stat, &player);
	system("cls");
	if (nullptr != player)
		PrintStatus(player);
	cout << "* You received 5 HP Potions and 5 MP Potions.\n";
	player->AddHPPC(5); player->AddMPPC(5);
	MainMenu(player);
	delete player;
}

int main()
{
	isGameStart = true;
	MakeDataPool();
	Game();
	return 0;
}

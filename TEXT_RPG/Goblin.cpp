#include "Goblin.h"
#include "Player.h"

Goblin::Goblin()
	: Monster("Goblin",
		500,
		100,
		20,
		eMonster::eGoblin)
{

}

Goblin::~Goblin()
{
}

int Goblin::attack(Player* player)
{
	cout << "[Goblin] Attack! -> ";

	int damage = GetATK() - player->Get(DEF);
	damage = (damage <= 0 ? 1 : damage);

	cout << damage << " damage to " << player->GetName() << "!\n";

	player->Damaged(damage);

	return damage;
}

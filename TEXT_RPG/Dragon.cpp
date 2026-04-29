#include "Dragon.h"
#include "Player.h"

Dragon::Dragon()
	: Monster("Dragon",
		10000,
		200,
		200,
		eMonster::eDragon)
{
}

Dragon::~Dragon()
{
}

int Dragon::attack(Player* player)
{
	cout << "[Dragon] Attack! -> ";

	int damage = GetATK() - player->Get(DEF);
	damage = (damage <= 0 ? 1 : damage);

	cout << damage << " damage to " << player->GetName() << "!\n";

	player->Damaged(damage);

	return damage;
}

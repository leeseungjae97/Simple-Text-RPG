#include "Slime.h"
#include "Player.h"

Slime::Slime()
	: Monster("Slime",
		100,
		70,
		10,
		eMonster::eSlime)
{
}

Slime::~Slime()
{
}

int Slime::attack(Player* player)
{
	cout << "[Slime] Attack! -> ";

	int damage = GetATK() - player->Get(DEF);
	damage = (damage <= 0 ? 1 : damage);

	cout << damage << " damage to " << player->GetName() << "!\n";

	player->Damaged(damage);

	return damage;
}

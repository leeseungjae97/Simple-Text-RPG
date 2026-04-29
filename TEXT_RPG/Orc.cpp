#include "Orc.h"
#include "Player.h"

Orc::Orc()
	: Monster("Orc",
		1000,
		150,
		50,
		eMonster::eOrc)
{
}

Orc::~Orc()
{
}

int Orc::attack(Player* player)
{
	cout << "[Orc] Attack! -> ";

	int damage = GetATK() - player->Get(DEF);
	damage = (damage <= 0 ? 1 : damage);

	cout << damage << " damage to " << player->GetName() << "!\n";

	player->Damaged(damage);

	return damage;
}

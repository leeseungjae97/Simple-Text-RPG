#include "Archer.h"
#include "Monster.h"

Archer::Archer(string name, int* stat)
	: Player(name, stat)
{
	m_job = eJob::eArcher;
	Add(ATK, 20);
	Add(DEF, 5);
	Add(MAX_HP, 5);
}

Archer::~Archer()
{
}

int Archer::attack(Monster* monster)
{
	if (nullptr == monster)
		return -1;

	cout << "[Archer] Shoots arrow! -> ";

	int damage = (m_stat[ATK] - monster->GetDEF()) / 3;
	damage = (damage <= 0 ? 1 : damage);

	cout << damage << " damage to " << monster->GetName() << "! (x3)\n";

	monster->AddHP(-damage * 3);

	return damage;
}

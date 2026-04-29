#include "Thief.h"
#include "Monster.h"

Thief::Thief(string name, int* stat)
	: Player(name, stat)
{
	m_job = eJob::eRouge;
	Add(ATK, 20);
	Add(MAX_HP, 10);
}

Thief::~Thief()
{
}

int Thief::attack(Monster* monster)
{
	if (nullptr == monster)
		return -1;

	cout << "[Rouge] Stabs dagger! -> ";

	int damage = (m_stat[ATK] - monster->GetDEF()) / 5;
	damage = (damage <= 0 ? 1 : damage);

	cout << damage << " damage to " << monster->GetName() << "! (x5)\n";

	monster->AddHP(-damage * 5);

	return damage;
}

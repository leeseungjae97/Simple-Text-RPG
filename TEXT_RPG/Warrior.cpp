#include "Warrior.h"
#include "Monster.h"

Warrior::Warrior(string name, int* stat)
	: Player(name, stat)
{
	m_job = eJob::eWarrior;
	Add(DEF, 10);
	Add(ATK, 10);
	Add(MAX_HP, 10);
}

Warrior::~Warrior()
{
}

int Warrior::attack(Monster* monster)
{
	if (nullptr == monster)
		return -1;
	cout << "[Warrior] Swings sword! -> ";

	int damage = m_stat[ATK] - monster->GetDEF();
	damage = (damage <= 0 ? 1 : damage);

	cout << damage << " damage to " << monster->GetName() << "!\n";

	monster->AddHP(-damage);

	return damage;
}

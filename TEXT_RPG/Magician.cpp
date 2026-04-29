#include "Magician.h"
#include "Monster.h"
Magician::Magician(string name, int* stat)
	: Player(name, stat)
{
	m_job = eJob::eMage;
	Add(MAX_MP, 30);
}

Magician::~Magician()
{
}

int Magician::attack(Monster* monster)
{
	if (nullptr == monster)
		return -1;

	cout << "[Mage] Fires fireball! -> ";

	int damage = (m_stat[ATK] - monster->GetDEF());
	damage = (damage <= 0 ? 1 : damage);

	cout << damage << " damage to " << monster->GetName() << "!\n";

	monster->AddHP(-damage);

	return damage;
}

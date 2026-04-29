#include "Monster.h"
#include "Player.h"

Monster::Monster(string name
	, int hp
	, int atk
	, int def
	, eMonster type)
	: m_name(name)
	, m_hp(hp)
	, m_maxHp(hp)
	, m_atk(atk)
	, m_def(def)
	, m_type(type)
{
}

Monster::~Monster()
{
}

void Monster::Restore()
{
	m_hp = m_maxHp;
}

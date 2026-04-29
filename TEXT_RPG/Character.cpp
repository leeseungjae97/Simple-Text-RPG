#include "Character.h"

Character::Character()
	: hpPCnt(0), mpPCnt(0)
{

}

Character::Character(string name, int hp, int mp, int atk, int def)
	: hpPCnt(0), mpPCnt(0)
{
	m_name = name;
	m_stat[0] = hp;
	m_stat[1] = mp;
	m_stat[2] = atk;
	m_stat[3] = def;
}

Character::Character(string name, int* stat)
	: hpPCnt(0), mpPCnt(0)
{
	m_name = name;
	for (int i = 0; i < 4; ++i)
		m_stat[i] = stat[i];
}

Character::~Character()
{

}

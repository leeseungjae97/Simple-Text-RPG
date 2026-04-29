#include "Player.h"

Player::Player()
{
}

Player::Player(string name, int* stat)
	: m_hpPCnt(0), m_mpPCnt(0), m_exp(0),
	m_maxExp(100), m_level(1), m_name(name)
{
	for (int i = 0; i < 4; ++i)
		m_stat[i] = stat[i];

	m_HP = m_stat[MAX_HP];
	m_MP = m_stat[MAX_MP];
}

Player::Player(string name, int max_hp, int max_mp, int atk, int def)
	: m_hpPCnt(0), m_mpPCnt(0), m_HP(max_hp), m_MP(max_mp), m_exp(0),
	m_maxExp(100), m_level(1), m_name(name)
{
	m_stat[MAX_HP] = max_hp;
	m_stat[MAX_MP] = max_mp;
	m_stat[ATK] = atk;
	m_stat[DEF] = def;
}

Player::~Player()
{
}

void Player::Damaged(int amount)
{
	m_HP = max(0, m_HP - amount);
}

bool Player::UseHPP()
{
	if (m_hpPCnt == 0)
	{
		cout << "NO HP Poition to used!\n";
		return false;
	}
	m_hpPCnt--;
	int restoreHP = min(m_stat[MAX_HP], m_HP + 50);
	cout << "* HP Potion used! HP restored by 50("<< m_HP <<" -> "<< m_HP + restoreHP <<")\n";
	m_HP = restoreHP;

	return true;
}

bool Player::UseMPP()
{
	if (m_mpPCnt == 0)
	{
		cout << "NO MP Poition to used!\n";
		return false;
	}
	m_mpPCnt--;
	int restoreMP = min(m_stat[MAX_MP], m_MP + 50);
	cout << "* MP Potion used! MP restored by 50(" << m_MP << " -> " << m_MP + restoreMP << ")\n";
	m_MP = restoreMP;

	return true;
}

void Player::SetPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
	(*p_HPPotion) = count;
	(*p_MPPotion) = count;
}

bool Player::AddExp(int value)
{
	m_exp += value;
	cout << " -> +" << value << " EXP! (EXP: " << m_exp << "/" << m_maxExp << ")\n";

	if (m_exp >= m_maxExp)
	{
		cout << "... Level up condition met\n";
		cout << " -> Level Up! Lv." << m_level << " -> Lv." << m_level + 1 << '\n';
		cout << " -> MAX HP + 10, MAX MP + 5, Attack +5\n";
		m_stat[MAX_HP] += 10;
		m_stat[MAX_MP] += 5;
		m_stat[ATK] += 5;

		m_level++;
		m_exp = 0;
		m_maxExp += 50;
		return true;
	}
	return false;
}

void Player::printPlayerStatus()
{
	cout << "------------------------------------\n";
	cout << "Name: "<< m_name << " | Job : " << jobs[static_cast<int>(m_job)] << " | Lv." << m_level << '\n';
	cout << "MAX HP : " << m_stat[MAX_HP] << " | MAX MP : " << m_stat[MAX_MP] << " | Attack : "<< m_stat[ATK] <<" | Defense : "<< m_stat[DEF] <<"\n";
	cout << "EXP : "<< m_exp <<"/"<< m_maxExp <<"\n";
	cout << "------------------------------------";
}

void Player::Restore()
{
	m_HP = m_stat[MAX_HP];
	m_MP = m_stat[MAX_MP];
}
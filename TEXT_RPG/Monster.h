#pragma once
#include "pch.h"

class Player;
struct Item;
class Monster
{
public:
	Monster(string name
		, int hp
		, int atk
		, int def
		, eMonster type);
	virtual ~Monster();

public:
	virtual int attack(Player* player) = 0;

	string GetName() { return m_name; }
	int GetHP() { return m_hp; }
	int GetATK() { return m_atk; }
	int GetDEF() { return m_def; }
	eMonster GetType() { return m_type; }

	void SetName(string name) { m_name = name; }
	void SetHP(int value) { m_hp = value; }
	void SetATK(int value) { m_atk = value; }
	void SetDEF(int value) { m_def = value; }
	void SetType(eMonster type) { m_type = type; }
	
	void AddHP(int value) { m_hp += value; }
	void AddATK(int value) { m_atk += value; }
	void AddDEF(int value) { m_def += value; }

	void Restore();
private:
	string m_name;
	int m_hp;
	int m_atk;
	int m_def;

	int m_maxHp;
	eMonster m_type;
};
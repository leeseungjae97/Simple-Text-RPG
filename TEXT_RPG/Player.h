#pragma once
#include "Character.h"

class Monster;
class Player
{
public:
	Player();
	Player(string name, int* stat);
	Player(string name, int max_hp, int max_mp, int atk, int def);
	virtual ~Player();

	virtual int attack(Monster* monster) = 0;

public:
	eJob GetJob() { return m_job; }
	void SetJob(eJob value) { m_job = value; }
	string GetJobName() { return jobs[m_job]; }

	void SetName(string name) { m_name = name; }
	string GetName() { return m_name; }

	void Set(int index, int stat) { m_stat[index] = stat; }
	int Get(int index) { return m_stat[index]; }
	void Add(int index, int amount) { m_stat[index] += amount; }
	void Mul(int index, int amount) { m_stat[index] *= amount; }
	void Div(int index, int amount) { m_stat[index] /= amount; }

	int* GetStatus() { return m_stat; }

	int GetHP() { return m_HP; }
	int GetMP() { return m_MP; }

	int GetHPPC() { return m_hpPCnt; }
	int GetMPPC() { return m_mpPCnt; }

	void Damaged(int amount);

	void SetHPPC(int hppcn) { m_hpPCnt = hppcn; }
	void SetMPPC(int mppcn) { m_mpPCnt = mppcn; }

	void AddHPPC(int amount) { m_hpPCnt += amount; }
	void AddMPPC(int amount) { m_mpPCnt += amount; }

	bool UseHPP();
	bool UseMPP();

	void SetPotion(int count, int* p_HPPotion, int* p_MPPotion);

	int GetLevel() { return m_level; }
	int GetMaxExp() { return m_maxExp; }
	int GetExp() { return m_exp; }

	int SetLevel(int value) { m_level = value; }
	int SetMaxExp(int value) { m_maxExp = value; }
	int SetExp(int value) { m_exp = value; }

	void AddLevel(int value) { m_level += value; }
	bool AddExp(int value);

	void Restore();

public:
	void printPlayerStatus();

protected:
	string m_name;
	int m_stat[SIZE] = { 0, };
	int m_HP;
	int m_MP;

	eJob m_job;
	int m_level;
	int m_maxExp;
	int m_exp;

	int m_hpPCnt;
	int m_mpPCnt;
};

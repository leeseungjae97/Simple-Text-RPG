#pragma once
#include "pch.h"

class Character
{
public:
	Character();
	Character(string name, int hp, int mp, int atk, int def);
	Character(string name, int* stat);
	~Character();

	void SetName(string name) { m_name = name; }
	string GetName() { return m_name; }

	void Set(int index, int stat) { m_stat[index] = stat; }
	int Get(int index) { return m_stat[index]; }
	void Add(int index, int amount) { m_stat[index] += amount; }
	void Mul(int index, int amount) { m_stat[index] *= amount; }
	void Div(int index, int amount) { m_stat[index] /= amount; }

	int* GetStatus() { return m_stat; }

	int GetHPPC() { return hpPCnt; }
	int GetMPPC() { return mpPCnt; }

	void SetHPPC(int hppcn) { hpPCnt = hppcn; }
	void SetMPPC(int mppcn) { mpPCnt = mppcn; }

	void AddHPPC(int amount) { hpPCnt += amount; }
	void AddMPPC(int amount) { mpPCnt += amount; }
private:
	string m_name;
	int m_stat[SIZE] = {0,};

	int hpPCnt;
	int mpPCnt;
};
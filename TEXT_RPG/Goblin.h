#pragma once
#include "Monster.h"

struct Item;
class Goblin : public Monster
{
public:
	Goblin();
	virtual ~Goblin();

	virtual int attack(Player* player) override;
private:
};
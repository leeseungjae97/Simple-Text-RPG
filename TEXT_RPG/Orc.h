#pragma once
#include "Monster.h"

struct Item;
class Orc : public Monster
{
public:
	Orc();
	virtual ~Orc();

	virtual int attack(Player* player) override;
private:
};
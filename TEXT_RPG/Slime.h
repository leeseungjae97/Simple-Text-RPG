#pragma once

#include "Monster.h"

struct Item;
class Slime : public Monster
{
public:
	Slime();
	virtual ~Slime();

	virtual int attack(Player* player) override;
private:
};
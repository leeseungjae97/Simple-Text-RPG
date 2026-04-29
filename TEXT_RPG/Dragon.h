#pragma once
#include "Monster.h"

struct Item;
class Dragon: public Monster
{
public:
	Dragon();
	virtual ~Dragon();

	virtual int attack(Player* player) override;
private:
};
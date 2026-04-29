#pragma once

#include "Player.h"

class Archer : public Player
{
public:
	Archer(string name, int* stat);
	virtual ~Archer();

	virtual int attack(class Monster* monster) override;
};
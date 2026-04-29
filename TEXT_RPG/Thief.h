#pragma once
#include "Player.h"

class Thief: public Player
{
public:
	Thief(string name, int* stat);
	virtual ~Thief();

	virtual int attack(class Monster* monster) override;
};
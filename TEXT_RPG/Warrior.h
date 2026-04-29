#pragma once
#include "Player.h"

class Warrior : public Player
{
public:
	Warrior(string name, int* stat);
	virtual ~Warrior();

	virtual int attack(class Monster* monster) override;
};
#pragma once
#include "Player.h"

class Magician : public Player
{
public:
	Magician(string name, int* stat);
	virtual ~Magician();

	virtual int attack(class Monster* monster) override;
};
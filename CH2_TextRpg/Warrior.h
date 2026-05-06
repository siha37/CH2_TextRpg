#pragma once
#include "Player.h"

class Warrior : public Player
{
public:
	Warrior(string _name, int _hp, int _mp, int _power, int _defence) : Player(_name, _hp, _mp, _power, _defence)
	{
		job = Jobs::Warrior;
		cout << "*You became a Warrior! (HP + " << pStat << ")" << endl;
		hp += pStat;
		maxhp += pStat;
	}

	virtual int attack(Monster* monster) override;
};


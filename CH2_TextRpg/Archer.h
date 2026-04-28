#pragma once
#include "Player.h"

class Archer : public Player
{
public:
	Archer(string _name, int _hp, int _mp, int _power, int _defence) : Player(_name, _hp, _mp, _power, _defence)
	{
		job = Jobs::Archer;
		cout << "*You became a Archer! (Power + " << pStat << ")" << endl;
		power += pStat;
	}

	int attack(Monster* monster) override;
};


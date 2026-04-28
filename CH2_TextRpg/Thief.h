#pragma once
#include "Player.h"

class Thief : public Player
{
public:
	Thief(string _name, int _hp, int _mp, int _power, int _defence) : Player(_name, _hp, _mp, _power, _defence)
	{
		job = Jobs::Rogue;
		cout << "*You became a Thief! (Defence + " << pStat << ")" << endl;
		defence += pStat;
	}

	virtual int attack(Monster* monster) override;
};


#pragma once
#include "Player.h"

class Magician : public Player
{
public:
	Magician(string _name, int _hp, int _mp, int _power, int _defence) : Player(_name, _hp, _mp, _power, _defence) 
	{
		job = Jobs::Mage;
		cout << "*You became a Magician! (MP + "<< pStat <<")" << endl;
		mp += pStat;
		maxmp += pStat;
	}

	virtual int attack(Monster* monster) override;
};


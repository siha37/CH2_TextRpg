#include "pch.h"
#include "Archer.h"

int Archer::attack(Monster* monster)
{
	cout << "* Fires a Arrow!" << endl;
	return Player::attack(monster);
}

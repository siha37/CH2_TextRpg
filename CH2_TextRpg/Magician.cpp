#include "pch.h"
#include "Magician.h"

int Magician::attack(Monster* monster)
{
	cout << "* Fires a fireball!" << endl;
	return Player::attack(monster);
}

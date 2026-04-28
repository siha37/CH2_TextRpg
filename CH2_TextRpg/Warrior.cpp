#include "pch.h"
#include "Warrior.h"

int Warrior::attack(Monster* monster)
{
	cout << "*Axe Slash" << endl;
	return Player::attack(monster);
}

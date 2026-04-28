#include "pch.h"
#include "Thief.h"

int Thief::attack(Monster* monster)
{
	cout << "*Knife Slash" << endl;
	return Player::attack(monster);
}

#include "pch.h"
#include "Thief.h"

int Thief::attack(Monster* monster)
{
	if (monster == nullptr)
		return 0;
	int damage = (power - monster->getDefence()) / 5;
	damage = damage <= 0 ? 1 : damage;
	monster->setHP(monster->getHP() - damage);
	monster->setHP(monster->getHP() - damage);
	monster->setHP(monster->getHP() - damage);
	monster->setHP(monster->getHP() - damage);
	monster->setHP(monster->getHP() - damage);

	cout << "[Rogue] Stabs dagger! -> " << damage << " damage to " << monster->getName() << "(x5)" << endl;

	return damage * 5;
}

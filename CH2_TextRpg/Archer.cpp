#include "pch.h"
#include "Archer.h"

int Archer::attack(Monster* monster)
{
	if (monster == nullptr)
		return 0;
	int damage = (power - monster->getDefence())/3;
	damage = damage <= 0 ? 1 : damage;
	monster->setHP(monster->getHP() - damage);
	monster->setHP(monster->getHP() - damage);
	monster->setHP(monster->getHP() - damage);
	
	cout << "[Archer] Shoots arrow! -> " << damage << " damage to "<<monster->getName() << "(x3)" << endl;

	return damage*3;
}

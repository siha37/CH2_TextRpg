#include "pch.h"
#include "Magician.h"

int Magician::attack(Monster* monster)
{
	if (monster == nullptr)
		return 0;
	int damage = (power - monster->getDefence());
	damage = damage <= 0 ? 1 : damage;
	monster->setHP(monster->getHP() - damage);

	cout << "[Mage] Fires fireball! -> " << damage << " damage to " << monster->getName()<< endl;

	return damage;
}

#include "pch.h"
#include "Warrior.h"

int Warrior::attack(Monster* monster)
{
	if (monster == nullptr)
		return 0;
	int damage = (power - monster->getDefence());
	damage = damage <= 0 ? 1 : damage;
	monster->setHP(monster->getHP() - damage);

	cout << "[Warrior] Swings sword! -> " << damage << " damage to " << monster->getName() << endl;

	return damage;
}

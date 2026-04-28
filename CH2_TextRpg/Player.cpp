#include "pch.h"
#include "Player.h"

int Player::attack(Monster* monster)
{
	if (monster == nullptr)
		return 0;
	int damage = power - monster->getDefence();
	damage = damage <= 0 ? 1 : damage;
	monster->setHP(monster->getHP() - damage);
	return damage;
}

void Player::printPlayerStatus()
{
	cout << "===========================================" << endl;
	cout << "Name: " << name << " | Job: " << JobToString() << " | Lv: " << level << endl;
	cout << "Hp: " << hp << " | Mp: " << mp << " | Attack: " << power<<" | Defense: " << defence << endl;
	cout << "===========================================" << endl;
}

string Player::printName()
{
	return name + "(" + JobToString() + ")";
}

int Player::getLevel()
{
	return level;
}

int Player::getHP()
{
	return hp;
}

int Player::getMP()
{
	return mp;
}

int Player::getPower()
{
	return power;
}

int Player::getDefence()
{
	return defence;
}

void Player::setLevel(int _level)
{
	level = _level;
}

void Player::setHP(int _hp)
{
	hp = _hp;
}

void Player::setMP(int _mp)
{
	mp = _mp;
}


string Player::JobToString()
{
	switch (job)
	{
	case Jobs::Warrior:
		return "Warrior";
	case Jobs::Mage:
		return "Mage";
	case Jobs::Rogue:
		return "Rogue";
	case Jobs::Archer:
		return "Archer";
	case Jobs::None:
	default:
		break;
	}
}

#include "pch.h"
#include "Player.h"



void Player::printPlayerStatus()
{
	cout << "===========================================" << endl;
	cout << "Name: " << name << " | Job: " << JobToString() << " | Lv: " << level << "(" << exp << "/" << maxExp << ")" << endl;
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
	hp = _hp > maxhp ? maxhp : _hp;
}

void Player::setMP(int _mp)
{
	mp = _mp > maxmp ? maxmp : _mp;
}


void Player::setExp(int amount)
{
	exp += amount;
	if (exp >= maxExp)
	{
		exp = exp - maxExp;
		maxExp += 100;
		setLevel(level + 1);
	}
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

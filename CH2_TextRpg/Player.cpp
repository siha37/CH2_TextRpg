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

void Player::setMaxHP(int _max)
{
	maxhp = _max;
}

void Player::setMaxMP(int _max)
{
	maxhp = _max;
}

void Player::setMP(int _mp)
{
	mp = _mp > maxmp ? maxmp : _mp;
}

void Player::addPower(int _power)
{
	power += _power;
}


void Player::setExp(int amount)
{
	cout << "\n-> +" << amount << " EXP!" << "(EXP: " << amount + exp << " / " << maxExp << ")" << endl;
	exp += amount;
	if (exp >= maxExp)
	{
		exp = exp - maxExp;
		maxExp += 100;
		setLevel(level + 1);
		cout << "... Level up condition met" << endl;
		cout << "-> level Up!" << "Lv." << level - 1 << " -> Lv." << level << endl;
		cout << "-> HP +10, MP +5, Attack +5" << endl;

		addPower(5);
		setMaxHP(maxhp + 5);
		setMaxMP(maxmp + 5);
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

#include "pch.h"
#include "Monster.h"
#include "Player.h"

Monster::Monster()
{
	name = "Slime";
	hp = 150;
	mp = 30;
	power = 20;
	defence = 10;
}

Monster::Monster(string name, int hp, int mp, int power, int defence)
{
	this->name = name;
	this->hp = hp;
	this->mp = mp;
	this->power = power;
	this->defence = defence;
}

Monster::~Monster()
{
}

int Monster::attack(Player* player)
{
	int damage = power - player->getDefence();
	damage = damage <= 0 ? 1 : damage;
	player->setHP(player->getHP() - damage);
	cout << "Slime Attack! -> " << damage << "damage to "<< player->printName()<<"!" << endl;
	return damage;
}

string Monster::getName()
{
	return name;
}

int Monster::getHP()
{
	return hp;
}

int Monster::getMP()
{
	return mp;
}

int Monster::getPower()
{
	return power;
}

int Monster::getDefence()
{
	return defence;
}

string Monster::getDropItemName()
{
	return dropItem.name;
}

Item Monster::getDropItem()
{
	return dropItem;
}

int Monster::getRewardExp()
{
	return exp;
}

void Monster::setHP(int _hp)
{
	hp = _hp;
}

void Monster::setMP(int _mp)
{
	mp = _mp;
}



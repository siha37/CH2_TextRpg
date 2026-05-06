#pragma once
#include "Player.h"

class Player;
class Monster
{
public:
	Monster();
	Monster(string name, int hp, int mp, int power, int defence);
	~Monster();

	int attack(Player* player);


	string getName();
	int getHP();
	int getMP();
	int getPower();
	int getDefence();
	string getDropItemName();
	Item getDropItem();
	int getRewardExp();

	void setHP(int _hp);
	void setMP(int _mp);

private:
	string name = "Slime";
	int hp = 150;
	int mp = 30;
	int power = 20;
	int defence = 10;
	int exp = 30;
	Item dropItem = Item(1,"Slime Jelly",3,1,false);
};


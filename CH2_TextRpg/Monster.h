#pragma once
#include "Player.h"

class Player;
class Monster
{
public:
	Monster();
	~Monster();

	int attack(Player* player);


	string getName();
	int getHP();
	int getMP();
	int getPower();
	int getDefence();
	string getDropItemName();

	void setHP(int _hp);
	void setMP(int _mp);

private:
	string name = "Slime";
	int hp = 150;
	int mp = 30;
	int power = 20;
	int defence = 10;
	string dropItemName = "";
	int dropItemPrice = 0;

};


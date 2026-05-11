#pragma once
#include "Monster.h"

class Monster;
class Player
{
public:
	Player(string _name, int _hp, int _mp, int _power, int _defence) 
		:name(_name),hp(_hp),mp(_mp),power(_power),defence(_defence),maxhp(_hp),maxmp(_mp){ }
	virtual ~Player() {}


	virtual int attack(Monster* monster)=0;


	void printPlayerStatus();
	string printName();

	int getLevel();
	int getHP();
	int getMP();
	int getPower();
	int getDefence();

	void setLevel(int _level);
	void setHP(int _hp);
	void setMaxHP(int _max);
	void setMaxMP(int _max);
	void setMP(int _mp);
	void setExp(int amount);
	void addPower(int _power);

protected:
	const int pStat = 30;
	string name = "";
	Jobs job = Jobs::None;
	int level=0;
	int hp = 0;
	int maxhp =0;
	int mp = 0;
	int maxmp = 0;
	int power = 0;
	int defence = 0;

	int exp = 0;
	int maxExp = 100;

	string JobToString();

};


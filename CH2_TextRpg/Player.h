#pragma once
class Player
{
public:
	Player(string _name, int _hp, int _mp, int _power, int _defence) 
		:name(_name),hp(_hp),mp(_mp),power(_power),defence(_defence){ }
	virtual ~Player() {}


	virtual void attack() = 0;


	void printPlayerStatus();


protected:
	const int pStat = 30;
	string name = "";
	Jobs job = Jobs::None;
	int level=0;
	int hp = 0;
	int mp = 0;
	int power = 0;
	int defence = 0;

	string JobToString();

};


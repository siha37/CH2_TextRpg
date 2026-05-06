#pragma once
#include "Monster.h"

class Room
{
public:
	Room(int ID,Monster monster):ID(ID), monster(monster) 
	{

	}
	~Room() 
	{
	}

	int GetId()
	{
		return ID;
	}
	Monster& GetMonster() 
	{
		return monster;
	}
	bool GetClear()
	{
		return IsClear;
	}

	void SetClear(bool isOn) 
	{
		IsClear = isOn;
	}
private:
	int ID;
	Monster monster;
	bool IsClear =false;
};


#include "pch.h"
#include "Player.h"
#include "Warrior.h"
#include "Thief.h"
#include "Archer.h"
#include "Magician.h"
#include "Monster.h"

//#include "PrintGuid.h"
//#include "UserData.h"

int main();

void printAttack(string hitter,int damage);
void printWin(string monster, string itemName);
void printLose(string loser);

int main()
{
	const int SIZE = 4;

	//UserData
	string name;
	int stat[SIZE] = { 0 };

	//Input
	short inputNumber =0;

	//Flag
	bool isGameStart = false;

	//Item
	int HPPotion = 5,MPPotion = 5;

	//Player
	Player* player = nullptr;

#pragma region START LINE

	//-------------START LINE--------------------

	cout << "===========================================" << endl;
	cout << "========[ Dungeon Escape Text RPG ]========" << endl;
	cout << "===========================================" << endl;
	cout << "Enter your hero's name : ";
	cin >> name;
	cout << "\n";

	while (true)
	{
		cout << "Enter HP and MP: ";
		cin >> stat[0] >> stat[1];

		if (stat[0] > 50 && stat[1] > 50)
		{
			break;
		}
		else
		{
			cout << "HP or MP is too low. Try again" << endl;
		}
	}

	while (true)
	{
		cout << "Enter Attack and Defense: ";
		cin >> stat[2] >> stat[3];
		if (stat[2] > 50 && stat[3] > 50)
		{
			break;
		}
		else
		{
			cout << "Attack or Defense is too low. Try again" << endl;
		}
	}
	cout << "\n";
	cout << "===========================================" << endl;
	cout << "    " << name << "'s Stats" << endl;
	cout << "===========================================" << endl;
	cout << "HP :" << stat[0] << "    " << "MP :" << stat[1] << endl;
	cout << "Attack :" << stat[2] << "    " << "Defence :" << stat[3] << endl;
	cout << "===========================================" << endl;


#pragma endregion
#pragma region STATE MANAGEMENT

	//-------------STATE MANAGEMENT--------------------
	while (!isGameStart)
	{
		cout << "\n";
		cout << "\033[32m* You received " << HPPotion << " HP Potions and " << MPPotion <<" MP Potions." << endl;
		cout << "===========================================" << endl;
		cout << "< Character Upgrade >\n1. HP UP    2. MP UP    3. Attack x2\n4. Defense x2  5. Show Stats  0. Start Game" << endl;
		cout << "===========================================\033[0m" << endl;
		cout << "Choose: ";
		cin >> inputNumber;
		cout << "\n";

		switch (inputNumber)
		{
		case 1:
			if(HPPotion > 0)
			{
				stat[0] += 20;
				HPPotion--;
				cout << "* HP increased by 20. (HP Potion used: " << HPPotion << " left)" << endl;
			}
			else
			{
				cout << "* HP Potion Empty" << endl;
			}
			break;
		case 2:
			if (MPPotion > 0)
			{
				stat[1] += 20;
				MPPotion--;
				cout << "* MP increased by 20. (MP Potion used: " << MPPotion << " left)" << endl;
			}
			else
			{
				cout << "* MP Potion Empty" << endl;
			}
			break;
		case 3:
			stat[3] *= 2;
			cout << "* Attack increased by 2 mutiply" << endl;
			break;
		case 4:
			stat[3] *= 2;
			cout << "* Defence increased by 2 mutiply" << endl;
			break;
		case 5:
			cout << "\n";
			cout << "===========================================" << endl;
			cout << "    " << name << "'s Stats" << endl;
			cout << "===========================================" << endl;
			cout << "HP :" << stat[0] << "    " << "MP :" << stat[1] << endl;
			cout << "Attack :" << stat[2] << "    " << "Defence :" << stat[3] << endl;
			cout << "===========================================" << endl;
			break;
		case 0:
			isGameStart = true;
			cout << "Game Start" << endl;
			break;
		default:
			break;
		}
	}

	Jobs job = Jobs::None;
	int jobNum = 0;

	cout << "< Job Selection >" << endl;
	cout << name << ", choose your job!" << endl;
	cout << "1. Warrior   2. Mage   3. Rogue   4. Archer" << endl;
	cout << "===========================================" << endl;
	cout << "Choose: ";
	cin >> jobNum;
	job = (Jobs)jobNum;

	switch (job)
	{
	case Jobs::Warrior:
		player = new Warrior(name, stat[0], stat[1], stat[2], stat[3]);
		break;
	case Jobs::Mage:
		player = new Magician(name, stat[0], stat[1], stat[2], stat[3]);
		break;
	case Jobs::Rogue:
		player = new Thief(name, stat[0], stat[1], stat[2], stat[3]);
		break;
	case Jobs::Archer:
		player = new Archer(name, stat[0], stat[1], stat[2], stat[3]);
		break;
	default:
		break;
	}
	player->printPlayerStatus();


#pragma endregion


	bool turn = true;

	Monster* monster = new Monster();
	cout << "Battle Start ! " << player->printName() << " VS " << monster->getName() << endl;

	while (player->getHP() > 0 && monster->getHP() > 0)
	{
		// Player
		if (turn)
		{
			printAttack(monster->getName(), player->attack(monster));
			turn = false;
		}
		// Monster
		else
		{
			printAttack(player->printName(), monster->attack(player));
			turn = true;
		}
		cout << endl;
		cout << "===========================================" << endl;
	}

	if (player->getHP() > 0)
	{
		printWin(monster->getName(), monster->getDropItemName());
	}
	else
	{
		printLose(player->printName());
	}

	delete player;
	return 0;
}	


void printAttack(string hitter, int damage) 
{
	cout << damage << "damage to " + hitter + "!" << endl;
}

void printWin(string monster, string itemName)
{
	cout << "★ Vitory!" << endl;
	cout << "-> Got : " +itemName  << endl;
	cout << "(Will be saved to inventory in the next STEP)" << endl;
}
void printLose(string loser)
{
	cout << " Lose!!!" + loser << endl;
}
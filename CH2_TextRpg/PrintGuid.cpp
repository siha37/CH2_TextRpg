#include "pch.h"
#include "PrintGuid.h"
#include "Room.h"

void PrintGuid::PrintLogo()
{
	cout << "===========================================" << endl;
	cout << "========[ Dungeon Escape Text RPG ]========" << endl;
	cout << "===========================================" << endl;
}

void PrintGuid::PrintStats(string name,int* stat)
{
	cout << "\n";
	cout << "===========================================" << endl;
	cout << "    " << name << "'s Stats" << endl;
	cout << "===========================================" << endl;
	cout << "HP :" << stat[0] << "    " << "MP :" << stat[1] << endl;
	cout << "Attack :" << stat[2] << "    " << "Defence :" << stat[3] << endl;
	cout << "===========================================" << endl;
}

void PrintGuid::PrintStats(string name, int hp, int mp, int power, int defence, int level)
{
	cout << "\n";
	cout << "===========================================" << endl;
	cout << "    " << name << "'s Stats" << endl;
	cout << "===========================================" << endl;
	cout << "LEVEL :" << level << "    " << endl;
	cout << "HP :" << hp << "    " << "MP :" << mp << endl;
	cout << "Attack :" << power << "    " << "Defence :" << defence << endl;
	cout << "===========================================" << endl;
}

void PrintGuid::PrintBattleStart(string player_name,string monster_name)
{
	cout << "\033[31mBattle Start ! " << player_name << " VS " << monster_name <<"\033[0m" << endl;
}

void PrintGuid::PrintBattleWin()
{
	cout << "★ Vitory!" << endl;
}

void PrintGuid::PrintBattleLose(string loser)
{
	cout << " Lose!!!" + loser << endl;
}

void PrintGuid::PrintMainMenu()
{
	cout << "\n\n=== Main Menu ===" << endl;
	cout << "1. Enter Dungeon" << endl;
	cout << "2. Check Inventory" << endl;
	cout << "3. Potion Shop" << endl;
	cout << "0. Quit" << endl;
}

void PrintGuid::PrintAttack(string hitter, int damage)
{
	cout <<"\033[31m"<< damage << "damage to " + hitter + "!"<<"\033[0m" << endl;
}

void PrintGuid::PrintStatUpgradeMenu(int HpPotion, int MpPotion)
{
	cout << "\n";
	cout << "\033[32m* You received " << HpPotion << " HP Potions and " << MpPotion << " MP Potions." << endl;
	cout << "===========================================" << endl;
	cout << "< Character Upgrade >\n1. HP UP    2. MP UP    3. Attack x2\n4. Defense x2  5. Show Stats  0. Start Game" << endl;
	cout << "===========================================\033[0m" << endl;
}

void PrintGuid::PrintStatUpgradePlus(string stat_name, int amount)
{
	cout << "* " + stat_name + " increased by " << amount << "." << endl;
}

void PrintGuid::PrintStatUpgradePlus(string stat_name, int amount, int beforeAmount,int afterAmount)
{
	cout << "* " + stat_name + " increased by " << amount << "("<<beforeAmount<<"->"<< afterAmount<<")" << endl;
}

void PrintGuid::PrintStatUpgradeMultiy(string stat_name, int amount)
{
	cout << "* " + stat_name + " increased by " << amount << "mutiply." << endl;
}

void PrintGuid::PrintItemAmount(string ItemName, int amount)
{
	cout << "(" << ItemName << " used: " << amount << " left)" << endl;
}

void PrintGuid::PrintItemEmpty(string ItemName)
{
	cout << "*" << ItemName << " Empty" << endl;
}

void PrintGuid::PrintItemGet(string ItemName, int amount)
{
	cout << "-> Got : " + ItemName <<"  +" << amount << endl;
	cout << "Saved to inventory" << endl;
}

void PrintGuid::PrintPotionShop()
{
	cout << "\n\n=== Potion Shop ===" << endl;
	cout << "1. Show all recipes" << endl;
	cout << "2. Search by potion name" << endl;
	cout << "3. Search by ingredient" << endl;
	cout << "0. Go back" << endl;


}

void PrintGuid::PrintSelectBattleMenu()
{
	cout << "\n\n=== Battle Menu ===" << endl;
	cout << "1. Attack" << endl;
	cout << "2. Use Item" << endl;
}

void PrintGuid::PrintBattleMap(vector<Room> rooms)
{
	cout << "[ Dungeon Floor 1 ]" << endl;
	bool isAllClear = true;



	for (int i = 0;i < rooms.size()-1;i++)
	{
		Room room = rooms[i];
		Monster& monster = room.GetMonster();
		string result = room.GetClear() ? "Clear" : "Unknown";

		cout << "Room " << room.GetId() << ":    " << monster.getName();
		cout << "       (HP " << monster.getHP() << ",  Attack " << monster.getPower() << ")";
		cout << "   -> " + result << endl;

		if (!room.GetClear())
		{
			isAllClear = false;
			break;
		}
	}
	if (isAllClear)
	{
		Room room = rooms[rooms.size()-1];
		Monster& monster = room.GetMonster();
		string result = room.GetClear() ? "Clear" : "Unknown";

		cout << "Boss Room Unlocked" << endl;
		cout << monster.getName() << "appears!";
		cout << "       (HP " << monster.getHP() << ",  Attack " << monster.getPower() << ")";
		cout << "   -> " + result << endl;

		if (room.GetClear())
		{
			cout << "Dragon defeated!\n== = GAME CLEAR!== = " << endl;
		}
	}

}

map<int, uint32_t> PrintGuid::PrintUseAbleInventryList(vector<Item> items)
{
	map<int, uint32_t> itemmap;

	if (items.size() == 0)
	{
		cout << "Inventory Null";
		return itemmap;
	}
	cout << "\nINVENTORY\n";
	
	for (int i = 0;i < items.size();i++)
	{
		cout << i << ". " << items[i].name << "  x" << items[i].amount << "(" << items[i].price << "G)" << endl;
		itemmap.insert(make_pair(i, items[i].ID));
	}
	return itemmap;
}








string PrintGuid::InputName()
{
	string name;
	cout << "Enter your hero's name : ";
	cin >> name;
	cout << "\n";
	return name;
}

int* PrintGuid::InputStats(int* stat)
{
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
	return stat;
}

void PrintGuid::PrintChooseJob(string name)
{
	cout << "< Job Selection >" << endl;
	cout << name << ", choose your job!" << endl;
	cout << "1. Warrior   2. Mage   3. Rogue   4. Archer" << endl;
	cout << "===========================================" << endl;
}

int PrintGuid::InputNum()
{
	cout << "Choose: ";
	int num;
	cin >> num;
	return num;
}

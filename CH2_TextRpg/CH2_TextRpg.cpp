#include "pch.h"
//#include "PrintGuid.h"
//#include "UserData.h"

int main()
{
	const int SIZE = 4;
	string name;
	int stat[SIZE] = { 0 };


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
}
#pragma once
static class PrintGuid
{
public:
	static void PrintLogo();
	static void PrintStats(string name, int* stat);
	static void PrintChooseJob(string name);
	static void PrintBattleStart(string player_name, string monster_name);
	static void PrintBattleWin();
	static void PrintBattleLose(string loser);
	static void PrintMainMenu();
	static void PrintAttack(string hitter, int damage);
	static void PrintStatUpgradeMenu(int HpPotion, int MpPotion);
	static void PrintStatUpgradePlus(string stat_name,int amount);
	static void PrintStatUpgradeMultiy(string stat_name,int amount);
	static void PrintItemAmount(string ItemName, int amount);
	static void PrintItemEmpty(string ItemName);
	static void PrintItemGet(string ItemName, int amount);
	static void PrintInventory(vector<Item> inventory);
	static void PrintPotionShop();

	static string InputName();
	static int* InputStats(int* stat);
	// 숫자 입력 공용
	static int InputNum();
};


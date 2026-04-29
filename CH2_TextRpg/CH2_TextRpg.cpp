#include "pch.h"
#include "Player.h"
#include "Warrior.h"
#include "Thief.h"
#include "Archer.h"
#include "Magician.h"
#include "Monster.h"
#include "AlchemyWorkshop.h"
#include "PrintGuid.h"


int main()
{
	const int SIZE = 4;

	//UserData
	string name;
	int stat[SIZE] = { 0 };

	//Input
	short inputNumber = 0;

	//Flag
	bool isGameStart = false;

	//Item
	int HPPotion = 5, MPPotion = 5;
	vector<Item> inventory;
	AlchemyWorkshop potionShop;

	//Player
	Player* player = nullptr;

	GameState gameState = GameState::Enter;

#pragma region START LINE

	//-------------START LINE--------------------

	PrintGuid::PrintLogo();
	name = PrintGuid::InputName();
	PrintGuid::InputStats(stat);
	PrintGuid::PrintStats(name, stat);

#pragma endregion

#pragma region STATE MANAGEMENT

	//-------------STATE MANAGEMENT--------------------
	while (!isGameStart)
	{
		PrintGuid::PrintStatUpgradeMenu(HPPotion, MPPotion);
		inputNumber = PrintGuid::InputNum();

		switch (inputNumber)
		{
		case 1:
			if (HPPotion > 0)
			{
				stat[0] += 20;
				HPPotion--;
				PrintGuid::PrintStatUpgradePlus("HP", 20);
				PrintGuid::PrintItemAmount("HP Potion", HPPotion);
			}
			else
			{
				PrintGuid::PrintItemEmpty("HP Potion");
			}
			break;
		case 2:
			if (MPPotion > 0)
			{
				stat[1] += 20;
				MPPotion--;
				PrintGuid::PrintStatUpgradePlus("MP", 20);
				PrintGuid::PrintItemAmount("MP Potion", MPPotion);
			}
			else
			{
				PrintGuid::PrintItemEmpty("MP Potion");
			}
			break;
		case 3:
			stat[2] *= 2;
			PrintGuid::PrintStatUpgradeMultiy("Attack", 2);
			break;
		case 4:
			stat[3] *= 2;
			PrintGuid::PrintStatUpgradeMultiy("Defence", 2);
			break;
		case 5:
			PrintGuid::PrintStats(name,stat);
			break;
		case 0:
			isGameStart = true;
			gameState = GameState::MainMenu;
			cout << "Game Start" << endl;
			break;
		default:
			break;
		}
	}

	Jobs job = Jobs::None;
	int jobNum = 0;

	PrintGuid::PrintChooseJob(name);
	job = (Jobs)PrintGuid::InputNum();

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



	Monster* monster = new Monster();

#pragma endregion


	while (isGameStart)
	{
		bool turn = true;
		string itemname ="";
		switch (gameState)
		{
		case GameState::Battle:
#pragma region Battle

			PrintGuid::PrintBattleStart(player->printName(), monster->getName());

			while (player->getHP() > 0 && monster->getHP() > 0)
			{
				// Player
				if (turn)
				{
					PrintGuid::PrintAttack(monster->getName(), player->attack(monster));
					turn = false;
				}
				// Monster
				else
				{
					PrintGuid::PrintAttack(player->printName(), monster->attack(player));
					turn = true;
				}
				cout << endl;
				cout << "===========================================" << endl;
				cout << endl;
			}

			if (player->getHP() > 0)
			{
				PrintGuid::PrintBattleWin();
				PrintGuid::PrintItemGet(monster->getDropItemName(), 1);
				Item dropItem = monster->getDropItem();
				uint32_t target_id = dropItem.ID;

				vector<Item>::iterator it = std::find_if(inventory.begin(), inventory.end(),
					[target_id](const Item& item) {
						return item.ID == target_id; // 여기서 CPU 수준의 비트 비교가 일어납니다.
					});
				if (it != inventory.end())
				{//찾음
					it->amount += dropItem.amount;
				}
				else
				{//없음
					inventory.push_back(dropItem);
				}
			}
			else
			{
				PrintGuid::PrintBattleLose(player->printName());
			}

			gameState = GameState::MainMenu;

#pragma endregion
			break;
		case GameState::MainMenu:
#pragma region MainMenuasd
			PrintGuid::PrintMainMenu();
			inputNumber = PrintGuid::InputNum();

			switch (inputNumber)
			{
			case 1:
				cout << "Enter Dungeon" << endl;
				gameState = GameState::Battle;
				break;
			case 2:
				PrintGuid::PrintInventory(inventory);
				break;
			case 3:
				gameState = GameState::PotionShop;
				break;
			case 0:
				isGameStart = false;
				gameState = GameState::Quit;
				cout << "Game Quit.." << endl;
				break;
			}
#pragma endregion
			break;
		case GameState::PotionShop:
#pragma region PotionShop

			PrintGuid::PrintPotionShop();
			inputNumber = PrintGuid::InputNum();
			
			switch (inputNumber)
			{
			case 1:
				potionShop.AllFindRecipe();
				break;
			case 2:
				cout << "Search potion name: ";
				cin >> itemname;
				potionShop.FindRecipeByPotionName(itemname);
				break;
			case 3:
				cout << "Search ingredient: ";
				cin >> itemname;
				potionShop.FindRecipeByMaterialName(itemname);
				break;
			case 4:
				gameState = GameState::MainMenu;
				break;
			}

#pragma endregion


			break;
		default:
			break;
		}

	}

	delete monster;
	delete player;
	return 0;
}	
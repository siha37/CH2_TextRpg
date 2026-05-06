#include "pch.h"
#include "Player.h"
#include "Warrior.h"
#include "Thief.h"
#include "Archer.h"
#include "Magician.h"
#include "Monster.h"
#include "AlchemyWorkshop.h"
#include "PrintGuid.h"
#include "InventoryManager.h"
#include "Room.h"

void SetPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
	// 포인터를 사용하지 않으면 주소값이 아닌 값의 복사만 이뤄져 함수 내 지역변수의 수치만 변경하고 제거된다.
	*p_HPPotion = count;
	*p_MPPotion = count;
}



int main()
{
	const int SIZE = 4;

	//UserData
	string name;
	//HP , MP , ATTACK , DEFENCE
	int stat[SIZE] = { 0 };

	//Input
	short inputNumber = 0;

	//Flag
	bool isGameStart = false;

	//Item
	int HPPotion = 0, MPPotion = 0;
	InventoryManager<Item> inventory = InventoryManager<Item>();
	AlchemyWorkshop potionShop;

	//Player
	Player* player = nullptr;

	GameState gameState = GameState::Enter;


	vector<Room> Rooms;
	Rooms.push_back(Room(0, Monster("Slime", 30, 15, 15, 10)));
	Rooms.push_back(Room(1, Monster("Goblin", 50, 25, 25, 15)));
	Rooms.push_back(Room(2, Monster("Orc", 80, 35, 35, 20)));
	Rooms.push_back(Room(3, Monster("Boss Dragon", 200, 60, 60, 20)));

#pragma region START LINE

	//-------------START LINE--------------------

	PrintGuid::PrintLogo();
	name = PrintGuid::InputName();
	PrintGuid::InputStats(stat);
	PrintGuid::PrintStats(name, stat);

#pragma endregion

#pragma region STATE MANAGEMENT

	SetPotion(5, &HPPotion, &MPPotion);
	Item hpPotion = Item(100, "HPPotion", 50, HPPotion,true);
	Item mpPotion = Item(101, "MPPotion", 50, MPPotion, true);
	inventory.InputItem(hpPotion);
	inventory.InputItem(mpPotion);

	//-------------STATE MANAGEMENT--------------------
	while (!isGameStart)
	{
		PrintGuid::PrintStatUpgradeMenu(HPPotion, MPPotion);
		inputNumber = PrintGuid::InputNum();

		switch (inputNumber)
		{
		case 1:
			if (inventory.GetAmount(100) > 0)
			{
				stat[0] += 20;
				inventory.UseItem(100, 1);
				PrintGuid::PrintStatUpgradePlus("HP", 20);
				PrintGuid::PrintItemAmount("HP Potion", inventory.GetAmount(100));
			}
			else
			{
				PrintGuid::PrintItemEmpty("HP Potion");
			}
			break;
		case 2:
			if (inventory.GetAmount(101) > 0)
			{
				stat[1] += 20;
				inventory.UseItem(101,1);
				PrintGuid::PrintStatUpgradePlus("MP", 20);
				PrintGuid::PrintItemAmount("MP Potion", inventory.GetAmount(101));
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



	Monster* monster = nullptr;

#pragma endregion


	string itemname = "";
	int RoomNum = -1;
	while (isGameStart)
	{
		switch (gameState)
		{
		case GameState::Battle:
#pragma region Battle

			if (monster == nullptr)
			{
				while(true)
				{
					PrintGuid::PrintBattleMap(Rooms);
					inputNumber = PrintGuid::InputNum();

					// 인덱스 검수
					if (inputNumber < Rooms.size() || inputNumber >= 0)
					{
						//전 단계 클리어 안함
						if (inputNumber > 0 && !Rooms[inputNumber - 1].GetClear())
						{
							cout << "Not Open" << endl;
						}
						else
						{
							cout << "Enter" << endl;
							RoomNum = inputNumber;
							monster = new Monster(Rooms[inputNumber].GetMonster());
							break;
						}
					}
				}

				PrintGuid::PrintBattleStart(player->printName(), monster->getName());
			}


			PrintGuid::PrintSelectBattleMenu();
			inputNumber = PrintGuid::InputNum();

			switch (inputNumber)
			{
			case 1:


				if (player->getHP() > 0 && monster->getHP() > 0)
				{
					cout << endl;
					cout << "===========================================" << endl;
					cout << endl;
					PrintGuid::PrintAttack(monster->getName(), player->attack(monster));
					cout << endl;
					cout << "===========================================" << endl;
					cout << endl;
					PrintGuid::PrintAttack(player->printName(), monster->attack(player));
					cout << endl;
					cout << "===========================================" << endl;
					cout << endl;
				}

				if (monster->getHP() <= 0)
				{
					PrintGuid::PrintBattleWin();
					PrintGuid::PrintItemGet(monster->getDropItemName(), 1);
					Item dropItem = monster->getDropItem();
					
					inventory.InputItem(dropItem);

					player->setExp(monster->getRewardExp());

					delete(monster);
					monster = nullptr;

					Rooms[RoomNum].SetClear(true);
					gameState = GameState::MainMenu;
				}
				else if(player->getHP() <= 0)
				{
					PrintGuid::PrintBattleLose(player->printName());
					delete(monster);
					monster = nullptr;
					gameState = GameState::MainMenu;
				}

				break;

			case 2:

				map<int, uint32_t> listNumMap = PrintGuid::PrintUseAbleInventryList(inventory.GetUseableItems());
				if (listNumMap.size() != 0)
				{
					inputNumber = PrintGuid::InputNum();
					auto itemid = listNumMap.find(inputNumber);
					if (itemid != listNumMap.end())
					{
						uint32_t id = itemid->second;
						inventory.UseItem(itemid->second,1);
						inventory.InputItem(Item(102, "Bottle", 2, 1, false));
						int amount = 50;
						if (id == 100)
						{
							amount = 50;
							int beforeAmount = player->getHP();
							player->setHP(player->getHP() + amount);
							PrintGuid::PrintStatUpgradePlus("HP", amount, beforeAmount, player->getHP());
							PrintGuid::PrintItemAmount("HP Potion", inventory.GetAmount(id));
						}
						else if(id == 101)
						{
							amount = 50;
							int beforeAmount = player->getMP();
							player->setMP(player->getMP() + amount);
							PrintGuid::PrintStatUpgradePlus("MP", amount, beforeAmount, player->getMP());
							PrintGuid::PrintItemAmount("MP Potion", inventory.GetAmount(id));
						}
					}
				}

				break;
			}
			
#pragma endregion
			break;
		case GameState::MainMenu:
#pragma region MainMenu
			PrintGuid::PrintMainMenu();
			inputNumber = PrintGuid::InputNum();

			switch (inputNumber)
			{
			case 1:
				cout << "Enter Dungeon" << endl;
				gameState = GameState::Battle;

				break;
			case 2:
				inventory.PrintAllItems();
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

			inventory.DispensePotion("HPPotion");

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
			case 0:
				gameState = GameState::MainMenu;
				break;
			}

#pragma endregion


			break;
		default:
			break;
		}

	}

	delete player;
	return 0;
}	
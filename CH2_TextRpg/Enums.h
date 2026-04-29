#pragma once

enum class Jobs {
	None=0,
	Warrior,
	Mage,
	Rogue,
	Archer
};

enum class GameState
{
	Enter = 0,
	Setting,
	Battle,
	MainMenu,
	PotionShop,
	Quit
};
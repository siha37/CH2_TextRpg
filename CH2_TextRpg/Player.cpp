#include "pch.h"
#include "Player.h"

void Player::printPlayerStatus() 
{
	cout << "===========================================" << endl;
	cout << "Name: " << name << " | Job: " << JobToString() << " | Lv: " << level << endl;
	cout << "Hp: " << hp << " | Mp: " << mp << " | Attack: " << power<<" | Defense: " << defence << endl;
	cout << "===========================================" << endl;
}

string Player::JobToString()
{
	switch (job)
	{
	case Jobs::Warrior:
		return "Warrior";
	case Jobs::Mage:
		return "Mage";
	case Jobs::Rogue:
		return "Rogue";
	case Jobs::Archer:
		return "Archer";
	case Jobs::None:
	default:
		break;
	}
}

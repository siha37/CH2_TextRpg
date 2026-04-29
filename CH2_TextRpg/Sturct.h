#pragma once
#include <string>

using namespace std;

struct Material
{
	Material(string itemname,int amount){
		this->itemname = itemname;
		this->amount = amount;
	}
	string itemname;
	int amount;
};

struct Item {
	Item(uint32_t id,string name,int price,int amount) {
		ID = id;
		this->name = name;
		this->price = price;
		this->amount = amount;
	}

	string name;
	uint32_t ID = 0;
	int price;
	int amount = 0;
	void PrintInfo() const {

	}
};

struct PotionRecipe {
	PotionRecipe(string result,vector<Material> materials)
	{
		this->result = result;
		this->materials = materials;
	}
	string result;
	vector<Material> materials;
};
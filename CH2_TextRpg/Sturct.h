#pragma once
#include <string>
struct Item {
	Item(uint32_t id,std::string name,int price,int amount) {
		ID = id;
		this->name = name;
		this->price = price;
		this->amount = amount;
	}

	std::string name;
	uint32_t ID = 0;
	int price;
	int amount = 0;
	void PrintInfo() const {

	}
};
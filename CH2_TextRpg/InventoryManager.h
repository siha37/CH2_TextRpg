#pragma once
#include "pch.h"

template<typename T>

class InventoryManager
{
public:

	InventoryManager(int capacity = 10) : capacity_(capacity), size_(0) 
	{
		inventory = new T[capacity_];
	}
	~InventoryManager() 
	{
		delete[] inventory;
	}
	void InputItem(Item dropItem) 
	{
		for (int i = 0; i < size_; i++)
		{
			if (inventory[i].ID == dropItem.ID)
			{
				inventory[i].amount += dropItem.amount;
				return;
			}
		}
		if (size_ < capacity_)
		{
			inventory[size_] = dropItem;
			size_++;
		}
		else
		{
			Resize();
			InputItem(dropItem);
		}
	}
	void UseItem(uint32_t target_id, int amount) 
	{
		for (int i = 0; i < size_; i++)
		{
			if (inventory[i].ID == target_id)
			{
				inventory[i].amount -= amount;
				if (inventory[i].amount <= 0)
				{
					// 아이템 삭제 로직 (뒤의 아이템들을 앞으로 당김)
					for (int j = i; j < size_ - 1; j++)
					{
						inventory[j] = inventory[j + 1];
					}
					size_--;
				}
				return;
			}
		}
	}
	void RemoveLastItem() 
	{
		if (size_ > 0) {
			size_--;
			cout << "Last Item Remove." << endl;
		}
		else {
			cout << "Target Item Empty" << endl;
		}
	}
	
	int GetAmount(uint32_t target_id) 
	{
		for (int i = 0; i < size_; i++)
		{
			if (inventory[i].ID == target_id)
			{
				return inventory[i].amount;
			}
		}
		return 0;
	}

	vector<Item> GetUseableItems() 
	{
		vector<Item> items = vector<Item>();
		for (int i = 0; i < size_; i++)
		{
			if (inventory[i].useable)
			{
				items.push_back(inventory[i]);
			}
		}
		return items;
	}
	int GetSize() 
	{
		return size_;
	}
	int GetCapacity() 
	{
		return capacity_;
	}

	void PrintAllItems() 
	{
		if (size_ == 0) {
			cout << "Inventory Empty" << endl;
			return;
		}

		cout << "--- Inventory List (Size: " << size_ << "/" << capacity_ << ") ---" << endl;
		for (int i = 0; i < size_; i++) {

			cout << i+1 << ". " << inventory[i].name << "  x" << inventory[i].amount << "  (" << inventory[i].price << "G)" << endl;
		}
	}

	void Resize()
	{
		cout << "Adding item... (" << size_ << "/" << capacity_ << " full)" << endl;
		cout << "-> Inventory auto-expanded! (" << capacity_ << " -> " << capacity_ * 2 << ")" << endl;
		cout << "Item added" << endl;
		capacity_ *= 2;
		T* newInven = new T[capacity_];
		for (int i = 0;i < size_;i++)
		{
			newInven[i] = inventory[i];
		}
		delete[] inventory;
		inventory = newInven;
	}
	bool compareByPrice(const Item& a, const Item& b)
	{
		return a.price > b.price;
	}
	void SortItems()
	{
		if (size_ <= 1) return;

		sort(inventory, inventory + size_, compareByPrice);
	}

	T* GetInven() 
	{
		return inventory;
	}

	void DispensePotion(string name)
	{
		auto stock = potionStock_.find(name);
		if (stock != potionStock_.end())
		{
			if (stock->second > 0)
			{
				cout << name << " stock: " << stock->second << endl;
				for (stock->second;stock->second > 0;stock->second--)
				{
					cout << "-> Dispense" << name << "(stock: " << stock->second - 1 << ")" << endl;
				}
				InputItem(Item(100, "HPPotion", 50, 1, true));
				ReturnPotion(name,&(stock->second));
			}
			else
			{

			}
		}
	}

	void ReturnPotion(string name,int* stock)
	{
		int amount = GetAmount(102);
		for (amount;amount > 0;amount--)
		{
			if (*stock >= 3)
			{
				break;
			}
			cout << "Return empty bottle  (stock : " << *stock+1 << ")" << endl;
			(*stock)++;
			UseItem(102, 1);
		}
	}


private:
	T* inventory;
	int capacity_;
	int size_;
	map<string, int> potionStock_ = { {"HPPotion",3} };
};


#include "pch.h"
#include "AlchemyWorkshop.h"

void AlchemyWorkshop::AllFindRecipe()
{
	for (PotionRecipe recipe : potionRecipe)
	{
		PrintRecipe(recipe);
	}
}

void AlchemyWorkshop::FindRecipeByPotionName(string name)
{
	for (PotionRecipe recipe : potionRecipe)
	{
		if (recipe.result == name)
		{
			PrintRecipe(recipe);
			return;
		}
	}
	cout << "not Found" << endl;
}

void AlchemyWorkshop::FindRecipeByMaterialName(string name)
{
	bool findflag = false;
	for (PotionRecipe recipe : potionRecipe)
	{
		for (Material material : recipe.materials)
		{
			if (material.itemname == name)
			{
				findflag = true;
				PrintRecipe(recipe);
				break;
			}
		}
	}
	if(!findflag)
		cout << "not Found" << endl;
}

void AlchemyWorkshop::PrintRecipe(PotionRecipe recipe)
{
	cout << "\n\n->" << recipe.result << ": (";
	for (Material material : recipe.materials)
	{
		cout << material.itemname << " x" << material.amount << ", ";
	}
	cout << ")" << endl;
}

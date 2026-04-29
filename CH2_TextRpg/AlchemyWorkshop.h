#pragma once

class AlchemyWorkshop
{
public:
	void AllFindRecipe();
	void FindRecipeByPotionName(string name);
	void FindRecipeByMaterialName(string name);

private:
	void PrintRecipe(PotionRecipe recipe);
	
private:
	vector<PotionRecipe> potionRecipe = vector<PotionRecipe>{ 
		PotionRecipe("HPPotion",{Material("Herb",1),Material("Clear Water",1)}),
		PotionRecipe("StaminaPotion",{Material("Herb",1),Material("Berry",1)})
	};
};


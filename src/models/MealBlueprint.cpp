#include "MealBlueprint.h"

namespace Models
{
	MealBlueprint::MealBlueprint(const std::string& name, int calories, int protein, int carbs, int fats)
		: m_name(name) , m_calories(calories) , m_protein(protein) , m_carbs(carbs) , m_fats(fats)
	{

	}

	std::string MealBlueprint::GetName() const
	{
		return m_name;
	}

	int MealBlueprint::GetCalories() const
	{
		return m_calories;
	}

	int MealBlueprint::GetProtein() const
	{
		return m_protein;
	}
	
	int MealBlueprint::GetCarbs() const
	{
		return m_carbs;
	}

	int MealBlueprint::GetFats() const
	{
		return m_fats;
	}
}

#pragma once
#pragma once
#include <string>

namespace Models
{

    class MealBlueprint
    {
    private:
        std::string m_name;
        int m_calories;
        int m_protein;
        int m_carbs;
        int m_fats;
    public:
        MealBlueprint(const std::string& name, int calories, int protein, int carbs, int fats);

        std::string GetName() const;
        int GetCalories() const;
        int GetProtein() const;
        int GetCarbs() const;
        int GetFats() const;
    };
}
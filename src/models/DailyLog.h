#pragma once
#include <string>
#include <vector>
#include "Exercise.h"

namespace Models
{
	class DailyLog
	{
	private:
		std::string m_date;

		int m_totalCalories;
		int m_protein;
		int m_carbs;
		int m_fats;

		std::vector<Exercise> m_exercises;
	public:
		DailyLog(const std::string& date);

		void AddCalories(int calories);
		void SetMacros(int protein, int carbs, int fats);
		void AddMacros(int protein, int carbs, int fats);
		void AddExercise(const Exercise& exercise);

		std::string GetDate() const;
		int GetTotalCalories() const;
		int GetProtein() const;
		int GetCarbs() const;
		int GetFats() const;
		const std::vector<Exercise>& GetExercises() const;
	};
}
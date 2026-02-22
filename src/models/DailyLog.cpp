#include "DailyLog.h"


namespace Models
{
	DailyLog::DailyLog(const std::string& date)
		:m_date(date), m_totalCalories(0), m_protein(0), m_carbs(0), m_fats(0)
	{
	}

	void DailyLog::AddCalories(int calories)
	{
		m_totalCalories += calories;
	}

	void DailyLog::SetMacros(int protein, int carbs, int fats)
	{
		m_protein = protein;
		m_carbs = carbs;
		m_fats = fats;
	}

	void DailyLog::AddMacros(int protein, int carbs, int fats)
	{
		m_protein += protein;
		m_carbs += carbs;
		m_fats += fats;
	}

	void DailyLog::AddExercise(const Exercise& exercise)
	{
		m_exercises.push_back(exercise);
	}

	std::string DailyLog::GetDate() const
	{
		return m_date;
	}

	int DailyLog::GetTotalCalories() const
	{
		return m_totalCalories;
	}

	int DailyLog::GetProtein() const
	{
		return m_protein;
	}

	int DailyLog::GetCarbs() const
	{
		return m_carbs;
	}

	int DailyLog::GetFats() const
	{
		return m_fats;
	}

	const std::vector<Exercise>& DailyLog::GetExercises() const
	{
		return m_exercises;
	}
}
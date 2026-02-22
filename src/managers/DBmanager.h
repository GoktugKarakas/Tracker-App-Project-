#pragma once
#include <string>
#include "../models/MealBlueprint.h"
#include "../models/UserProfile.h"
#include "../models/DailyLog.h"
#include <vector>

namespace Managers
{
	class DataBaseManager
	{
	private:
		std::string m_directoryPath;

	public:
		DataBaseManager(const std::string& directoryPath = "data/");

		std::vector<std::string> GetSavedLogDates() const;
		
		bool SaveLog(const Models::DailyLog& log) const;
		Models::DailyLog LoadLog(const std::string& date)const;

		bool SaveBlueprint(const Models::MealBlueprint& blueprint) const;
		std::vector<Models::MealBlueprint> LoadBlueprints() const;

		// User profile I/O part (started commenting cuz codes getting bigger)
		bool SaveProfile(const Models::UserProfile& profile) const;
		Models::UserProfile LoadProfile() const;
	};
}
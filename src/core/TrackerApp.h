#pragma once
#include "../models/DailyLog.h"
#include "../managers/DBmanager.h"
#include "../models/UserProfile.h"

namespace Core
{
	class TrackerApp
	{
	private:
		void ApplyTheme();

		Models::DailyLog m_currentlog;
		Managers::DataBaseManager m_dbManager;
		Models::UserProfile m_userProfile;

		std::vector<Models::MealBlueprint> m_savedBlueprints;

		char m_bpInputName[128] = {};
		int m_bpInputCalories = 0;
		int m_bpInputProtein = 0;
		int m_bpInputCarbs = 0;
		int m_bpInputFats = 0;

		int m_inputCalories = 0;
		int m_inputProtein = 0;
		int m_inputCarbs = 0;
		int m_inputFats = 0;

		char m_inputExerciseName[128] = {};
		int m_inputSets = 0;
		int m_inputReps = 0;
		float m_inputWeight = 0.0f;

		float m_inputWeightLog = 0.0f;

		std::vector<std::string> m_availableDates;
	public:
		TrackerApp();
		~TrackerApp();
		TrackerApp(const TrackerApp&) = delete;
		TrackerApp& operator =(const TrackerApp&) = delete;

		void RenderUI();
	};
}
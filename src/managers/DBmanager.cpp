#include "DBmanager.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>

namespace Managers
{
	DataBaseManager::DataBaseManager(const std::string& directoryPath)
		: m_directoryPath(directoryPath)
	{
		std::filesystem::create_directories(m_directoryPath);
	}

	bool DataBaseManager::SaveLog(const Models::DailyLog& log) const
	{
		std::string filePath = m_directoryPath + log.GetDate() + ".csv";

		std::ofstream outFile(filePath);
		if (!outFile.is_open())
			return false;

		outFile << "MACROS," << log.GetTotalCalories() << ","
			<< log.GetProtein() << "," << log.GetCarbs() << "," << log.GetFats() << "\n";

		for (const auto& ex : log.GetExercises())
		{
			outFile << "EXERCISE," << ex.GetName() << ","
				<< ex.GetSets() << "," << ex.GetReps() << "," << ex.GetWeight() << "\n";
		}
		outFile.close();
		return true;
	}

	Models::DailyLog DataBaseManager::LoadLog(const std::string& date) const
	{
		Models::DailyLog loadedLog(date);
		std::string filePath = m_directoryPath + date + ".csv";
		std::ifstream inFile(filePath);

		if (!inFile.is_open())
			return loadedLog;


		std::string line;

		while (std::getline(inFile, line))
		{
			std::stringstream ss(line);
			std::string type;

			std::getline(ss, type, ',');

			if (type == "MACROS")
			{
				std::string cal, pro, carb, fat;
				std::getline(ss, cal, ',');
				std::getline(ss, pro, ',');
				std::getline(ss, carb, ',');
				std::getline(ss, fat, ',');

				loadedLog.AddCalories(std::stoi(cal));
				loadedLog.AddMacros(std::stoi(pro), std::stoi(carb), std::stoi(fat));
			}
			else if (type == "EXERCISE")
			{
				std::string name, sets, reps, weight;
				std::getline(ss, name, ',');
				std::getline(ss, sets, ',');
				std::getline(ss, reps, ',');
				std::getline(ss, weight, ',');

				Models::Exercise ex(name, std::stoi(sets), std::stoi(reps), std::stof(weight));
				loadedLog.AddExercise(ex);
			}
		}
		inFile.close();
		return loadedLog;
	}

	bool DataBaseManager::SaveBlueprint(const Models::MealBlueprint& blueprint) const
	{
		std::string filePath = m_directoryPath + "blueprints.csv";
		std::ofstream outFile(filePath, std::ios::app);

		if (!outFile.is_open())
			return false;

		outFile << blueprint.GetName() << ","
			<< blueprint.GetCalories() << ","
			<< blueprint.GetProtein() << ","
			<< blueprint.GetCarbs() << ","
			<< blueprint.GetFats() << "\n";

		outFile.close();
		return true;
	}

	std::vector<Models::MealBlueprint> DataBaseManager::LoadBlueprints() const
	{
		std::vector<Models::MealBlueprint> blueprints;
		std::string filePath = m_directoryPath + "blueprints.csv";

		std::ifstream inFile(filePath);

		if (!inFile.is_open())
			return blueprints;

		std::string line;
		while (std::getline(inFile, line))
		{
			std::stringstream ss(line);
			std::string name, cal, pro, carb, fat;

			std::getline(ss, name, ',');
			std::getline(ss, cal, ',');
			std::getline(ss, pro, ',');
			std::getline(ss, carb, ',');
			std::getline(ss, fat, ',');

			if (line.empty() && !cal.empty())
			{
				try
				{
					blueprints.emplace_back(name, std::stoi(cal), std::stoi(pro), std::stoi(carb), std::stoi(fat));
				}
				catch (const std::exception&)
				{
					continue;
				}
			}
		}
		inFile.close();
		return blueprints;
	}

	// ============ USER PROFILE PART ============ 

	bool DataBaseManager::SaveProfile(const Models::UserProfile& profile) const
	{
		std::string filePath = m_directoryPath + "profile.csv";

		std::ofstream outFile(filePath);
		if (!outFile.is_open())
		{
			return false;
		}

		outFile << "PROFILE" << profile.GetAge() << "," << profile.GetHeight() << "\n";

		for (float weight : profile.GetWeightHistory())
		{
			outFile << "WEIGHTIN," << weight << "\n";
		}
		outFile.close();
		return true;
	}

	Models::UserProfile DataBaseManager::LoadProfile() const
	{
		std::string filePath = m_directoryPath + "profile.csv";
		std::ifstream inFile(filePath);

		if (!inFile.is_open())
		{
			return Models::UserProfile(20, 190.0f, 0.0f);
		}

		int age = 20;
		float height = 190.0f;
		std::vector<float> history;

		std::string line;
		while (std::getline(inFile, line))
		{
			std::stringstream ss(line);
			std::string type;
			std::getline(ss, type, ',');


			try
			{
				if (type == "PROFILE")
				{
					std::string ageStr, heightStr;
					std::getline(ss, ageStr, ',');
					std::getline(ss, heightStr, ',');

					if (!ageStr.empty() && !heightStr.empty())
					{
						age = std::stoi(ageStr);
						height = std::stof(heightStr);
					}
				}
				else if (type == "WEIGHTIN")
				{
					std::string weightStr;
					std::getline(ss, weightStr, ',');

					if (!weightStr.empty())
					{
						history.push_back(std::stof(weightStr));
					}
				}
			}
			catch (const std::exception&) { continue; }
		}
		inFile.close();

		Models::UserProfile loadedProfile(age, height, 0.0f);

		for (float w : history)
		{
			loadedProfile.AddWeighIn(w);
		}
		return loadedProfile;
	}

	std::vector<std::string> DataBaseManager::GetSavedLogDates() const
	{
		std::vector<std::string> dates;

		for (const auto& entry : std::filesystem::directory_iterator(m_directoryPath))
		{
			if (entry.is_regular_file())
			{
				std::string filename = entry.path().filename().string();

				if (filename != "blueprints.csv" && filename != "profile.csv" && filename.ends_with(".csv"))
				{
					dates.push_back(filename.substr(0, filename.length() - 4));
				}
			}
		}
		std::sort(dates.rbegin(), dates.rend());
		return dates;
	}
}
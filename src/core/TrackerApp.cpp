#include <imgui.h>
#include <cstring>
#include <chrono> 
#include <ctime>
#include "TrackerApp.h"

namespace Core
{
	static std::string GetSystemDate()
	{
		auto now = std::chrono::system_clock::now();
		std::time_t now_c = std::chrono::system_clock::to_time_t(now);
		struct tm timeinfo;
		localtime_s(&timeinfo, &now_c); // Windows-safe time conversion

		char buffer[20];
		std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &timeinfo);
		return std::string(buffer);
	}

	TrackerApp::TrackerApp()
		: m_currentlog(GetSystemDate())
	{
		ApplyTheme();

		m_currentlog = m_dbManager.LoadLog(m_currentlog.GetDate());
		m_savedBlueprints = m_dbManager.LoadBlueprints();
		m_userProfile = m_dbManager.LoadProfile();

		m_availableDates = m_dbManager.GetSavedLogDates();

		std::memset(m_inputExerciseName, 0, sizeof(m_inputExerciseName));
		std::memset(m_bpInputName, 0, sizeof(m_bpInputName));
	}

	TrackerApp::~TrackerApp()
	{
		m_dbManager.SaveLog(m_currentlog);
		m_dbManager.SaveProfile(m_userProfile);
	}

	void TrackerApp::RenderUI()
	{
		ImGui::Begin("Calorie - Lifting Tracker");

		//Left Panel Part

		ImGui::BeginChild("Left Panel", ImVec2(200, 0), true);

		ImGui::Text("History");
		ImGui::Separator();

		if (ImGui::Button("Jump to Today", ImVec2(-1, 0)))
		{
			m_dbManager.SaveLog(m_currentlog);
			m_currentlog = m_dbManager.LoadLog(GetSystemDate());
		}

		ImGui::Spacing();

		for (const auto& date : m_availableDates)
		{
			bool isSelected = (m_currentlog.GetDate() == date);
			if (ImGui::Selectable(date.c_str(), isSelected))
			{
				m_dbManager.SaveLog(m_currentlog);
				m_currentlog = m_dbManager.LoadLog(date);
			}
		}
		ImGui::EndChild();

		ImGui::SameLine();

		//Right Panel Part

		ImGui::BeginChild("Right Panel", ImVec2(0, 0), false);

		// ============= Weight Prog Part ============= 
		if (ImGui::CollapsingHeader("Weight Progression"))
		{
			ImGui::Text("Current Weight: %.1f kg", m_userProfile.GetWeight());
			ImGui::Spacing();

			ImGui::InputFloat("Today's Weight (kg)", &m_inputWeightLog, 0.1f, 1.0f, "%.1f");
			if (ImGui::Button("Log Weigh-In"))
			{
				if (m_inputWeightLog > 0.0f)
				{
					m_userProfile.AddWeighIn(m_inputWeightLog);
					m_dbManager.SaveProfile(m_userProfile);
					m_inputWeightLog = 0.0f;
				}
			}
			ImGui::Spacing();
			ImGui::Separator();
			ImGui::Spacing();

			const auto& history = m_userProfile.GetWeightHistory();

			if (history.size() > 0)
			{
				float minW = history[0];
				float maxW = history[0];
				for (float w : history)
				{
					if (w < minW)
						minW = w;
					if (w > maxW)
						maxW = w;
				}

				float scaleMin = minW - 2.0f;
				float scaleMax = maxW + 2.0f;

				ImGui::Text("Trend Line:");

				ImGui::PlotLines("##WeightGraph",
					history.data(),
					static_cast<int>(history.size()),
					0,
					"Weight (kg)",
					scaleMin,
					scaleMax,
					ImVec2(0, 100));
			}
			else
			{
				ImGui::TextDisabled("No weight history available. Log a weight to begin.");
			}
		}
		ImGui::Separator();


		if (ImGui::CollapsingHeader("Meal Blueprints"))
		{
			ImGui::Text("Saved Meals:");

			int bpIndex = 0;

			for (const auto& bp : m_savedBlueprints)
			{
				ImGui::BulletText("%s (%d kcal) - %dP | %dC | %dF",
					bp.GetName().c_str(), bp.GetCalories(), bp.GetProtein(), bp.GetCarbs(), bp.GetFats());

				ImGui::SameLine();
				ImGui::PushID(bpIndex);

				if (ImGui::Button("Quick Add"))
				{
					m_currentlog.AddCalories(bp.GetCalories());
					m_currentlog.AddMacros(bp.GetProtein(), bp.GetCarbs(), bp.GetFats());
				}
				ImGui::PopID();

				bpIndex++;
			}


			ImGui::Spacing();
			ImGui::Separator();
			ImGui::Spacing();

			ImGui::Text("Create New Blueprint:");
			ImGui::InputText("Blueprint Name", m_bpInputName, sizeof(m_bpInputName));
			ImGui::InputInt("BP Calories", &m_bpInputCalories);
			ImGui::InputInt("BP Protein (g)", &m_bpInputProtein);
			ImGui::InputInt("BP Carbs (g)", &m_bpInputCarbs);
			ImGui::InputInt("BP Fats (g)", &m_bpInputFats);

			if (ImGui::Button("Save as Blueprint"))
			{
				if (m_bpInputName[0] != '\0')
				{
					Models::MealBlueprint newBp(m_bpInputName, m_bpInputCalories, m_bpInputProtein, m_bpInputCarbs, m_bpInputFats);

					m_dbManager.SaveBlueprint(newBp);
					m_savedBlueprints.push_back(newBp);

					std::memset(m_bpInputName, 0, sizeof(m_bpInputName));
					m_bpInputCalories = m_bpInputProtein = m_bpInputCarbs = m_bpInputFats = 0;
				}
			}
		}

		if (ImGui::Button("Save data to disk"))
		{
			if (m_dbManager.SaveLog(m_currentlog))
			{
				ImGui::OpenPopup("Save Confirmation");
			}
		}
		ImGui::Separator();

		ImVec2 center = ImGui::GetMainViewport()->GetCenter();
		ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

		if (ImGui::BeginPopupModal("Save Confirmation", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			ImGui::Text("Your workout and diet data has been successfully saved to disk.");
			ImGui::Separator();
			ImGui::Spacing();

			if (ImGui::Button("OK", ImVec2(120, 0)))
			{
				ImGui::CloseCurrentPopup();
			}
			ImGui::EndPopup();
		}

		ImGui::Text("Today's date is: %s", m_currentlog.GetDate().c_str());
		ImGui::Separator();

		ImGui::Text("Total Calories Consumed: %d kcal", m_currentlog.GetTotalCalories());
		ImGui::Text("Macros: %d Protein | %d Carbs | %d Fat",
			m_currentlog.GetProtein(),
			m_currentlog.GetCarbs(),
			m_currentlog.GetFats());

		ImGui::Spacing();
		ImGui::Text("Log a Meal:");
		ImGui::InputInt("Calories", &m_inputCalories);
		ImGui::InputInt("Protein (g)", &m_inputProtein);
		ImGui::InputInt("Carbs (g)", &m_inputCarbs);
		ImGui::InputInt("Fats (g)", &m_inputFats);

		if (ImGui::Button("Submit Meal"))
		{
			m_currentlog.AddCalories(m_inputCalories);
			m_currentlog.AddMacros(m_inputProtein, m_inputCarbs, m_inputFats);
			m_inputCalories = m_inputProtein = m_inputCarbs = m_inputFats = 0;
		}

		ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing();

		ImGui::Text("Log an Exercise:");
		ImGui::InputText("Exercise Name", m_inputExerciseName, sizeof(m_inputExerciseName));
		ImGui::InputInt("Sets", &m_inputSets);
		ImGui::InputInt("Reps", &m_inputReps);
		ImGui::InputFloat("Weight (kg)", &m_inputWeight, 1.0f, 5.0f, "%.1f");

		if (ImGui::Button("Submit Exercise"))
		{
			if (m_inputExerciseName[0] != '\0')
			{
				Models::Exercise newExercise(m_inputExerciseName, m_inputSets, m_inputReps, m_inputWeight);
				m_currentlog.AddExercise(newExercise);

				std::memset(m_inputExerciseName, 0, sizeof(m_inputExerciseName));
				m_inputSets = m_inputReps = 0;
				m_inputWeight = 0.0f;
			}
		}

		ImGui::Spacing();
		ImGui::Separator();

		ImGui::Text("Today's Workout:");

		for (const auto& exercise : m_currentlog.GetExercises())
		{
			ImGui::BulletText("%s: %d sets of %d reps @ %.1f kg",
				exercise.GetName().c_str(),
				exercise.GetSets(),
				exercise.GetReps(),
				exercise.GetWeight());
		}
		ImGui::EndChild();
		ImGui::End();
	}

	void TrackerApp::ApplyTheme()
	{
		ImGuiStyle& style = ImGui::GetStyle();

		style.WindowRounding = 8.0f;
		style.FrameRounding = 6.0f;
		style.GrabRounding = 6.0f;
		style.PopupRounding = 6.0f;
		style.ChildRounding = 6.0f;

		style.FramePadding = ImVec2(8.0f, 4.0f);
		style.ItemSpacing = ImVec2(8.0f, 6.0f);

		ImVec4* colors = style.Colors;

		colors[ImGuiCol_WindowBg] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
		colors[ImGuiCol_ChildBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
		colors[ImGuiCol_PopupBg] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
		colors[ImGuiCol_Border] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);

		colors[ImGuiCol_FrameBg] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
		colors[ImGuiCol_FrameBgHovered] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
		colors[ImGuiCol_FrameBgActive] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);

		colors[ImGuiCol_Header] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
		colors[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
		colors[ImGuiCol_HeaderActive] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);

		colors[ImGuiCol_Button] = ImVec4(0.55f, 0.15f, 0.15f, 1.00f);
		colors[ImGuiCol_ButtonHovered] = ImVec4(0.65f, 0.20f, 0.20f, 1.00f);
		colors[ImGuiCol_ButtonActive] = ImVec4(0.75f, 0.25f, 0.25f, 1.00f);

		colors[ImGuiCol_CheckMark] = ImVec4(0.90f, 0.30f, 0.30f, 1.00f);
		colors[ImGuiCol_SliderGrab] = ImVec4(0.65f, 0.20f, 0.20f, 1.00f);
		colors[ImGuiCol_SliderGrabActive] = ImVec4(0.80f, 0.25f, 0.25f, 1.00f);

		colors[ImGuiCol_PlotLines] = ImVec4(0.90f, 0.30f, 0.30f, 1.00f);
		colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.40f, 0.40f, 1.00f);

		colors[ImGuiCol_TitleBg] = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);
		colors[ImGuiCol_TitleBgActive] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
		colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
	}
}
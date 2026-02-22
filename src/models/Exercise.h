#pragma once
#include <string>

namespace Models
{
	class Exercise
	{
	private:
		std::string m_name;
		int m_sets;
		int m_reps;
		float m_weight;
	public:
		Exercise(const std::string& name, int sets, int reps, float weight);

		std::string GetName() const;
		int GetSets() const;
		int GetReps() const;
		float GetWeight() const;

		void SetName(const std::string& name);
		void SetSets(int sets);
		void SetReps(int reps);
		void SetWeight(float weight);
	};
}

#include "Exercise.h"


namespace Models
{
	Models::Exercise::Exercise(const std::string& name, int sets, int reps, float weight)
		: m_name(name), m_sets(sets), m_reps(reps), m_weight(weight)
	{
	}

	std::string Exercise::GetName() const
	{
		return m_name;
	}

	int Exercise::GetSets() const
	{
		return m_sets;
	}

	int Exercise::GetReps() const
	{
		return m_reps;
	}

	float Exercise::GetWeight() const
	{
		return m_weight;
	}

	void Exercise::SetName(const std::string& name)
	{
		m_name = name;
	}

	void Exercise::SetSets(int sets)
	{
		m_sets = sets;
	}

	void Exercise::SetReps(int reps)
	{
		m_reps = reps;
	}

	void Exercise::SetWeight(float weight)
	{
		m_weight = weight;
	}
}
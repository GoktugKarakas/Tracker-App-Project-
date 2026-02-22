#include "UserProfile.h"

namespace Models
{
	UserProfile::UserProfile(int age, float heightCm, float weightKg)
		: m_age(age), m_heightCm(heightCm), m_weightKg(weightKg)
	{
		if (weightKg > 0.0f)
		{
			m_weightHistory.emplace_back(weightKg);
		}
	}

	void UserProfile::AddWeighIn(float weightKg)
	{
		m_weightKg = weightKg;
		m_weightHistory.emplace_back(weightKg);
	}

	int UserProfile::GetAge() const
	{
		return m_age;
	}

	float UserProfile::GetHeight() const
	{
		return m_heightCm;
	}

	float UserProfile::GetWeight() const
	{
		return m_weightKg;
	}

	const std::vector<float>& UserProfile::GetWeightHistory() const
	{
		return m_weightHistory;
	}
}
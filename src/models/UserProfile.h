#pragma once
#include <vector>

namespace Models
{
	class UserProfile
	{
	private:
		int m_age;
		float m_heightCm;
		float m_weightKg;
		std::vector<float> m_weightHistory;
	public:
		
		UserProfile(int age = 20, float heightCm = 190.0f, float weightKg = 0.0f);

		void AddWeighIn(float weightKg);

		int GetAge() const;
		float GetHeight() const; 
		float GetWeight() const; 

		const std::vector<float>& GetWeightHistory() const;

	};
}
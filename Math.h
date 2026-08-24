#ifndef MATH_H
#define MATH_H

#include <SFML/System/Vector2.hpp>
#include <cmath>

namespace Math
{
	inline float MousePosition(const float position)
	{
		return std::floor(position / 80.f) * 80.f + 40.f;
	}

	inline float HelpDistance(const float positionEntity, const float positionOther)
	{
		return std::abs(positionEntity - positionOther);
	}

	inline float HelpOverlap(const float measureEntity, const float measureOther, const float distance)
	{
		return measureEntity / 2 + measureOther / 2 - distance;
		
	}

	inline sf::Vector2f Overlap(const Entity& entity, const Entity& other)
	{
		float distanceY = HelpDistance(entity.GetPosition().y, other.GetPosition().y);
		float distanceX = HelpDistance(entity.GetPosition().x, other.GetPosition().x);

		float overlapY = HelpOverlap(entity.GetData().height, other.GetData().height, distanceY);
		float overlapX = HelpOverlap(entity.GetData().width, other.GetData().width, distanceX);

		return { overlapX, overlapY };
	}

	inline bool CloseEnough(const Entity& entity, const Entity& other)
	{
		float distanceX = std::abs(other.GetPosition().x - entity.GetPosition().x);
		float distanceY = std::abs(other.GetPosition().y - entity.GetPosition().y);

		if (distanceX <= 200.0f && distanceY <= 200.0f)
		{
			return true;
		}

		return false;
	}
};

#endif 


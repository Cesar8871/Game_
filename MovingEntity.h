#ifndef MOVINGENITY_H
#define MOVINGENITY_H

#include "Entity.h"

class MovingEntity : public Entity
{
public:
	
	enum class Object
	{
		Platform,
		Press
	};

	explicit MovingEntity(const sf::Texture& texture);
	~MovingEntity() override = default;

private:
	sf::Vector2f m_Start;
	sf::Vector2f m_End;

	sf::Vector2f m_Velocity;

	bool m_Direction;

	int m_Timer;
};

#endif 

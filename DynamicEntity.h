#ifndef DYNAMICENTITY_H
#define DYNAMICENTITY_H

#include "Entity.h"

class DynamicEntity : public Entity
{
public:

	explicit DynamicEntity(const sf::Texture& texture);
	~DynamicEntity() override = default;

	void SetGrounded(const bool is)
	{
		m_IsGrounded = is;
	}

	void SetVelocity(const sf::Vector2f& velocity)
	{
		m_Velocity = velocity;
	}

	bool GetIsGrounded() const
	{
		return m_IsGrounded;
	}

	sf::Vector2f GetVelocity() const
	{
		return m_Velocity;
	}


private:
	sf::Vector2f m_Velocity;

	bool m_IsGrounded = false;

};

#endif


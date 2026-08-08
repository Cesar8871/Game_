#include "Entity.h"

Entity::Entity(const sf::Texture& texture, Type type) 
	: m_Sprite(texture), m_Type(type)
{
}

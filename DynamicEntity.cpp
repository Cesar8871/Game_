#include "DynamicEntity.h"

DynamicEntity::DynamicEntity(const sf::Texture& texture)
	: Entity(texture, Entity::Type::Dynamic)
{
}
#include "ItemEntity.h"

ItemEntity::ItemEntity(const sf::Texture& texture, ItemType type): 
	Entity(texture, Entity::Type::Item),
	m_ItemType(type)
{
}

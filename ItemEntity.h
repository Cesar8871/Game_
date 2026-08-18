#ifndef ITEMENTITY_H
#define ITEMENTITY_H

#include "Entity.h"

class ItemEntity : public Entity
{
public:

    enum class ItemType
    {
        None,
        MoveLeft,
        MoveRight,
        Jump
    };

	explicit ItemEntity(const sf::Texture& texture, ItemType type);
	~ItemEntity() override = default;

    ItemType GetItemType() const
    {
        return m_ItemType;
    }

private:
    ItemType m_ItemType;
};

#endif
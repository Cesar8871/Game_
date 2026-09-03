#ifndef ITEMENTITY_H
#define ITEMENTITY_H

class ItemEntity
{
public:

    enum class ItemType
    {
        None,
        MoveLeft,
        MoveRight,
        Jump
    };

	ItemEntity(ItemType type);
	~ItemEntity() = default;

    ItemType GetItemType() const
    {
        return m_ItemType;
    }

private:
    ItemType m_ItemType;
};

#endif
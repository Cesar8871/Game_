#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <SFML/Graphics/RenderWindow.hpp>
#include "DynamicEntity.h"
#include "ItemEntity.h"

class Player : public DynamicEntity
{
public:
	Player(const sf::Texture& texture);
	~Player() override = default;

	enum class Direction
	{
		Up,
		Down,
		Right,
		Left
	};

	void UpdatePlayer();

	void ChangeRoom(Direction direction, sf::Vector2f& newDoorPosition, sf::Vector2f& offset);

	void SetSlot(int index, ItemEntity::ItemType action);

	ItemEntity::ItemType GetSlot(int index);

private:
	void Action(ItemEntity::ItemType action, sf::Vector2f& playerMovementDirection);

	std::array<ItemEntity::ItemType, 3> m_ActionSlots = {
		ItemEntity::ItemType::None,
		ItemEntity::ItemType::None,
		ItemEntity::ItemType::None
	};

	int m_Timer = 0;
};

namespace Constant
{
	namespace PlayerPhysics
	{
		inline constexpr float k_Speed = 450.0f;
		inline constexpr float k_Jump = 700.0f;
	}
}

#endif

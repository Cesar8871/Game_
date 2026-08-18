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

	void UpdatePlayer();

private:
	void Action(ItemEntity::ItemType action, sf::Vector2f& playerMovementDirection);

	std::array<ItemEntity::ItemType, 3> m_ActionSlots = {
		ItemEntity::ItemType::None,
		ItemEntity::ItemType::None,
		ItemEntity::ItemType::None
	};
};

namespace Constant
{
	namespace PlayerPhysics
	{
		inline constexpr float k_Speed = 450.0f;
		inline constexpr float k_Jump = 650.0f;
	}
}

#endif

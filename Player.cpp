#include "Player.h"

Player::Player(const sf::Texture& texture)
	: DynamicEntity(texture)
{
    m_ActionSlots[0] = ItemEntity::ItemType::MoveLeft;  
    m_ActionSlots[1] = ItemEntity::ItemType::Jump;      
    m_ActionSlots[2] = ItemEntity::ItemType::MoveRight;
}

void Player::UpdatePlayer()
{
    sf::Vector2f playerMovementDirection = sf::Vector2f(0.0f, 0.0f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        Action(m_ActionSlots[0], playerMovementDirection);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        Action(m_ActionSlots[1], playerMovementDirection);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        Action(m_ActionSlots[2], playerMovementDirection);
    }

    sf::Vector2f currentVelocity = this->GetVelocity();

    currentVelocity.x = playerMovementDirection.x * Constant::PlayerPhysics::k_Speed;

    this->SetVelocity(currentVelocity);
}

void Player::Action(ItemEntity::ItemType action, sf::Vector2f& playerMovementDirection)
{
    switch (action)
    {
    case ItemEntity::ItemType::MoveLeft:
        playerMovementDirection += sf::Vector2f(-1.0f, 0.0f);
        break;

    case ItemEntity::ItemType::MoveRight:
        playerMovementDirection += sf::Vector2f(1.0f, 0.0f);
        break;

    case ItemEntity::ItemType::Jump:
        if (this->GetIsGrounded())
        {
            sf::Vector2f velocity = this->GetVelocity();
            this->SetVelocity({ velocity.x , -Constant::PlayerPhysics::k_Jump });
            this->SetGrounded(false);
        }
        break;

    case ItemEntity::ItemType::None:
    default:
        break;
    }
}

void Player::SetSlot(int index, ItemEntity::ItemType action)
{
    m_ActionSlots[index] = action;
}

ItemEntity::ItemType Player::GetSlot(int index)
{
    return m_ActionSlots[index];
}

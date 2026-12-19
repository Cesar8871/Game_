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
    if (m_Timer == 0) 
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

        if (currentVelocity.y < 0.0f && playerMovementDirection.y == 0.0f)
        {
            currentVelocity.y *= 0.7f;
        }

        this->SetVelocity(currentVelocity);
    }
    else
    {
        m_Timer += -1;
    }
}

void Player::ChangeRoom(Direction direction, sf::Vector2f& newDoorPosition, sf::Vector2f& offset)
{
    switch (direction)
    {
    case Direction::Right:
        this->SetPosition({newDoorPosition.x + ((this->GetData().width / 2) + 85.0f), newDoorPosition.y + offset.y });
        m_Timer = 12;

        this->SetVelocity({ 300.0f , this->GetVelocity().y });
        break;

    case Direction::Left:
        this->SetPosition({ newDoorPosition.x - ((this->GetData().width / 2) + 5.0f), newDoorPosition.y + offset.y });
        m_Timer = 12;

        this->SetVelocity({ -300.0f , this->GetVelocity().y });
        break;

    case Direction::Down:
        this->SetPosition({ newDoorPosition.x + offset.x, newDoorPosition.y + ((this->GetData().height / 2) + 85.0f) });
        m_Timer = 12;

        this->SetVelocity({ 0.0f , this->GetVelocity().y});

        break;

    case Direction::Up:
        this->SetPosition({ newDoorPosition.x + offset.x, newDoorPosition.y - ((this->GetData().height / 2) + 5.0f) });
        m_Timer = 12;

        if (this->GetDirection() == 1)
        {
            this->SetVelocity({ 400.0f, -400.0f });
        }
        else if (this->GetDirection() == -1)
        {
            this->SetVelocity({ -400.0f, -400.0f });
        }
        break;

    }
}

void Player::Action(ItemEntity::ItemType action, sf::Vector2f& playerMovementDirection)
{
    switch (action)
    {
    case ItemEntity::ItemType::MoveLeft:
        playerMovementDirection += sf::Vector2f(-1.0f, 0.0f);
        this->SetDirection(-1);
        break;

    case ItemEntity::ItemType::MoveRight:
        playerMovementDirection += sf::Vector2f(1.0f, 0.0f);
        this->SetDirection(1);
        break;

    case ItemEntity::ItemType::Jump:
        if (this->GetIsGrounded())
        {
            sf::Vector2f velocity = this->GetVelocity();
            this->SetVelocity({ velocity.x , -Constant::PlayerPhysics::k_Jump });
            this->SetGrounded(false);
        }

        playerMovementDirection += sf::Vector2f(0.0f, -1.0f);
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



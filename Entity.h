#ifndef ENTITY_H
#define ENTITY_H

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

class Entity : public sf::Drawable
{
public:

	enum class Type
	{
		Static,
		Dynamic,
		Item,
		Moving
	};

	struct Data
	{
		float width = 0.0f;
		float height = 0.0f;

		int textureNumber = -1;

		bool isAlive = true;
	};

	explicit Entity(const sf::Texture& texture) : Entity(texture, Type::Static) {}
	virtual ~Entity() = default;

	void Move(const sf::Vector2f& offset)
	{
		m_Sprite.move(offset);
	}

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override
	{
		target.draw(m_Sprite, states);
	}

	Data GetData() const
	{
		return m_Data;
	}

	sf::Vector2f GetPosition() const
	{
		return m_Sprite.getPosition();
	}

	void SetTexture(const sf::Texture& texture) 
	{
		m_Sprite.setTexture(texture);
	}

	void SetScale(const sf::Vector2f& scale)
	{
		m_Sprite.setScale(scale);
	}

	void SetOrigin(const sf::Vector2f& origin)
	{
		m_Sprite.setOrigin(origin);
	}

	void SetPosition(const sf::Vector2f& position)
	{
		m_Sprite.setPosition(position);
	}

	void SetTextureRect(const sf::IntRect& rect)
	{
		m_Sprite.setTextureRect(rect);
	}

	void SetSprite(const sf::Sprite& sprite)
	{
		m_Sprite = sprite;
	}

	void SetRectangle(const sf::Vector2f& dimension)
	{
		m_Data.width = dimension.x;
		m_Data.height = dimension.y;
	}

	void SetTextureNumber(const int index)
	{
		m_Data.textureNumber = index;
	}

	void SetIsAlive(const bool isAlive)
	{
		m_Data.isAlive = isAlive;
	}

protected:
	Entity(const sf::Texture& texture, Type type);

private:  
	sf::Sprite m_Sprite;

	Data m_Data;

	Type m_Type;

};

#endif

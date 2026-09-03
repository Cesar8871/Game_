#ifndef ROOM_H
#define ROOM_H

#include <SFML/System/Vector2.hpp>
#include <vector>

class Room
{
public:
	Room(const std::vector<int>& levelArray, const int width, const int height);
	~Room() = default;

	void SetLevelArray(const std::vector<int>& levelArray)
	{
		m_LevelArray = levelArray;
	}

	void SetWidth(const int width)
	{
		m_Width = width;
	}

	void SetHeight(const int height)
	{
		m_Height = height;
	}

	void SetSpawn(const sf::Vector2f spawn)
	{
		m_Spawn = spawn;
	}

	void SetTile(const int index, const int tile)
	{
		m_LevelArray[index] = tile;
	}

	const std::vector<int>& GetLevelArray() const
	{
		return m_LevelArray;
	}

	int GetWidth() const
	{
		return m_Width;
	}

	int GetHeight() const
	{
		return m_Height;
	}

	sf::Vector2f GetSpawn() const
	{
		return m_Spawn;
	}

private:
	std::vector<int> m_LevelArray;

	int m_Width;

	int m_Height;

	sf::Vector2f m_Spawn;
};

#endif
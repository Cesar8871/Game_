#ifndef GAME_H
#define GAME_H

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <vector>
#include <map>
#include <unordered_map>
#include <fstream>
#include <memory>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include "Entity.h"
#include "DynamicEntity.h"
#include "ItemEntity.h"
#include "Player.h"
#include "TileMap.h"
#include "Room.h"


class Game 
{
public:
	Game();
	~Game() = default;

	enum class GameMode
	{
		Play,
		LevelEditor
	};

	enum class Scroll
	{
		Up,
		Down,
		None
	};

	enum class CollisionMode
	{
		Horizontal,
		Vertical,
		Object
	};

	void Run();

private:

	void UpdatePlay();
	void UpdateLevelEditor();
	void UpdatePhysics(DynamicEntity& entity, int indexFor); //-----------------------------------------------------ok!
	void UpdateCamera();

	void BlocksCollision(DynamicEntity& entity, CollisionMode axis, int indexFor); //-----------------------------------------------------ok!

	sf::Vector2i DoorPosition(int roomIndex, int index);

	void NewPositionPlayer(int oldIndex, int newIndex);

	void ProcessCollisionX(DynamicEntity& entity, int cloumn); //-----------------------------------------------------ok!
	void ProcessCollisionX(DynamicEntity& entity, DynamicEntity& other); //-----------------------------------------------------ok!

	void ProcessCollisionY(DynamicEntity& entity, int row); //-----------------------------------------------------ok!
	void ProcessCollisionY(DynamicEntity& entity, DynamicEntity& other); //-----------------------------------------------------ok!

	void SpikeCollision(sf::Vector2f position); //-----------------------------------------------------ok!

	void DrawAssignBubble(); //-----------------------------------------------------ok!

	void Draw(); //-----------------------------------------------------ok!
	void DrawLevelEditor(); //-----------------------------------------------------ok!

	void GeneralInput();
	void InputPlay();
	void InputLevelEditor();

	void CreateTile(const sf::Vector2f& position); //-----------------------------------------------------ok!

	void DeleteTile(const sf::Vector2f& position); //-----------------------------------------------------ok!

	void SaveLevel(const std::string& filepath); //-----------------------------------------------------ok!
	void LoadLevel(const std::string& filepath); //-----------------------------------------------------ok!

private:

	GameMode m_Mode;
	sf::RenderWindow m_Window;
	sf::View m_Camera;
	sf::Time m_DeltaTime;
	sf::Font m_Font;

	sf::Texture m_TextureMap;

	Player m_Player;

	Scroll m_ScrollInput;

	int m_Index;
	std::vector<int> m_AvailableIds;

	std::vector<Room> m_Rooms;
	int m_IndexRoom;

	std::map<int, sf::Sprite> m_TilesOptions;

	std::unordered_map<int, ItemEntity::ItemType> m_ActionMap;
	std::pair<ItemEntity::ItemType, sf::Vector2f> m_ItemToAssign = { ItemEntity::ItemType::None, { 0.0f, 0.0f } };

	TileMap m_TileMap;

	std::vector<std::unique_ptr <DynamicEntity>> m_Entities;
	
};

namespace Constant
{
	namespace Sprite 
	{
		inline constexpr sf::Vector2f k_Player_Size = { 80.0f, 60.0f };
		inline constexpr sf::Vector2f k_Sprite_Size = { 80.0f, 80.0f };
		inline constexpr sf::Vector2f k_Item_Size = { 80.0f, 160.0f };

		inline constexpr sf::Vector2f k_Sprite_Scale = { 5.0f, 5.0f };
		inline constexpr sf::Vector2f k_Sprite_Origin = { 8.0f, 8.0f };
	}
	
	namespace Physics
	{
		inline constexpr float k_Speed = 450.0f;
		inline constexpr float k_Gravity = 1200.0f;
		inline constexpr float k_Max_Speed_Fall = 1500.0f;
		inline constexpr sf::Vector2f k_Max_Distance = { 480.0f, 480.0f };
	}
	
}

#endif


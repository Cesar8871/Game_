#ifndef GAME_H
#define GAME_H

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Time.hpp>
#include <vector>
#include <map>
#include <unordered_map>
#include <fstream>
#include "Entity.h"
#include "DynamicEntity.h"
#include "ItemEntity.h"
#include "Player.h"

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

	void Run();

private:

	void UpdatePlay();
	void UpdateLevelEditor();
	void UpdatePhysics();
	void UpdateCamera();

	void ProcessCollisionX(DynamicEntity& entity, Entity& other);
	void ProcessCollisionX(DynamicEntity& entity, DynamicEntity& other);

	void ProcessCollisionY(DynamicEntity& entity, Entity& other);
	void ProcessCollisionY(DynamicEntity& entity, DynamicEntity& other);

	void CheckItem();
	void DrawAssignBubble();

	void Draw();
	void DrawLevelEditor();

	void GeneralInput();
	void InputPlay();
	void InputLevelEditor();

	void CreateTile(const sf::Vector2f& position);
	void CreateTile(const sf::Vector2f& position, int index);

	void DeleteTile(const sf::Vector2f& position);

	void CreateItem(const sf::Vector2f& position);
	void CreateItem(const sf::Vector2f& position, int index);

	void DeleteItem(const sf::Vector2f& position);

	void SaveLevel(const std::string& filepath);
	void LoadLevel(const std::string& filepath);

private:
	ItemEntity::ItemType CalculateItemType(int index) const;

	GameMode m_Mode;
	sf::RenderWindow m_Window;
	sf::View m_Camera;
	sf::Time m_DeltaTime;


	sf::Texture m_TextureMap;

	Player m_Player;

	DynamicEntity m_TileTest; //

	Scroll m_ScrollInput;

	int m_Index;
	std::vector<int> m_AvailableIds;

	std::map<int, sf::Sprite> m_TilesOptions;

	std::unordered_map<int, ItemEntity::ItemType> m_ActionMap;
	ItemEntity* m_ItemToAssign = nullptr;

	std::vector<Entity> m_Tiles;
	std::vector<DynamicEntity*> m_Entities;
	std::vector<ItemEntity*> m_Items;

	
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


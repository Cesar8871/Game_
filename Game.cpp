
#include <cmath>
#include <algorithm>
#include <iostream>
#include <string>
#include <SFML/Graphics/RectangleShape.hpp>
#include "Game.h"
#include "Math.h"


Game::Game() :
    m_Mode(GameMode::Play),
    m_Window(sf::VideoMode({ 1920, 1070 }), "Title"),
    m_TextureMap("Images/TileMap.png"),
    m_Player(m_TextureMap),
    m_TileTest(m_TextureMap),
    m_ScrollInput(Scroll::None),
    m_Index(0)
    
{
    m_Player.SetTextureRect(sf::IntRect({ 0, 0 }, { 16, 16 }));
    m_Player.SetScale(Constant::Sprite::k_Sprite_Scale);
    m_Player.SetPosition(sf::Vector2f(960, 560));
    m_Player.SetOrigin(Constant::Sprite::k_Sprite_Origin);
    m_Player.SetRectangle(Constant::Sprite::k_Player_Size);

    m_Player.SetSlot(0, ItemEntity::ItemType::MoveLeft);
    m_Player.SetSlot(1, ItemEntity::ItemType::Jump);
    m_Player.SetSlot(2, ItemEntity::ItemType::MoveRight);
    
    m_Camera.setSize(sf::Vector2f(m_Window.getSize()));
    m_Camera.setCenter(m_Player.GetPosition());

    //
    m_TileTest.SetTextureRect(sf::IntRect({ 0, 16 }, { 16, 16 }));
    m_TileTest.SetScale(Constant::Sprite::k_Sprite_Scale);
    m_TileTest.SetPosition(sf::Vector2f(1060, 560));
    m_TileTest.SetOrigin(Constant::Sprite::k_Sprite_Origin);
    m_TileTest.SetRectangle(Constant::Sprite::k_Sprite_Size);
    //

    m_Entities.push_back(&m_Player);
    m_Entities.push_back(&m_TileTest);

    for (int x = 1; x < 4; ++x)
    {
        for (int y = 0; y < 8; ++y)
        {
            int Id = (x * 100) + y;

            sf::Sprite tile(m_TextureMap);
            tile.setTextureRect(sf::IntRect({ y * 16, x * 16 }, { 16, 16 }));
            tile.setScale(Constant::Sprite::k_Sprite_Scale);
            tile.setOrigin(Constant::Sprite::k_Sprite_Origin);

            m_TilesOptions.emplace(Id, tile);
            m_AvailableIds.push_back(Id);
        }
    }

    m_ActionMap[200] = ItemEntity::ItemType::Jump;
    m_ActionMap[201] = ItemEntity::ItemType::MoveRight;
    m_ActionMap[203] = ItemEntity::ItemType::MoveLeft;

    LoadLevel("Levels/level1.txt");
}

void Game::Run()
{
    sf::Clock clock;
    sf::Time accumulator = sf::Time::Zero;

    const sf::Time fixedTimeStep = sf::seconds(1.f / 60.f);

    while (m_Window.isOpen())
    {
        sf::Time dt = clock.restart();
        accumulator += dt;

        if (accumulator > sf::seconds(0.25f)) {
            accumulator = sf::seconds(0.25f);
        }

        GeneralInput();

        while (accumulator >= fixedTimeStep)
        {
            m_DeltaTime = fixedTimeStep;

            switch (m_Mode)
            {
            case GameMode::Play:
                UpdatePlay();
                break;
            case GameMode::LevelEditor:
                UpdateLevelEditor();
                break;
            }

            accumulator -= fixedTimeStep;
        }

        Draw();
    }

    SaveLevel("Levels/level1.txt");
}

void Game::Draw()
{
    m_Window.setView(m_Camera);

    m_Window.clear();

    for (const Entity& entity : m_Tiles)
    {
        m_Window.draw(entity);
    }

    for (const ItemEntity* item : m_Items)
    {
        m_Window.draw(*item);
    }

    m_Window.setView(m_Camera);

    for (const DynamicEntity* entity : m_Entities)
    {
        m_Window.draw(*entity);
    }

    if (m_Mode == GameMode::LevelEditor)
    {
        DrawLevelEditor();
    }

    if (m_ItemToAssign != nullptr && m_Mode == GameMode::Play) {
        DrawAssignBubble();
    }

    m_Window.display();
}

void Game::DrawLevelEditor()
{
    sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);

    int currentId = m_AvailableIds[m_Index];

    m_TilesOptions.at(currentId).setPosition(m_Window.mapPixelToCoords(mousePosition));

    m_Window.draw(m_TilesOptions.at(currentId));
}


void Game::GeneralInput()
{
    m_ScrollInput = Scroll::None;

    while (const auto event = m_Window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_Window.close();
        }
        else if (const auto* scroll = event->getIf<sf::Event::MouseWheelScrolled>())
        {
            if (scroll->delta > 0)
            {
                m_ScrollInput = Scroll::Up;
            }
            else
            {
                m_ScrollInput = Scroll::Down;
            }
        }
    }

    static bool MWasPressed = false;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::M))
    {
        if (!MWasPressed)
        {
            if (m_Mode == GameMode::Play)
            {
                m_Mode = GameMode::LevelEditor;
            }
            else
            {
                m_Mode = GameMode::Play;

            }
        }

        MWasPressed = true;
    }
    else
    {
        MWasPressed = false;
    }

    switch (m_Mode)
    {
    case GameMode::Play:
        InputPlay();
        break;
    case GameMode::LevelEditor:
        InputLevelEditor();
        break;
    }
}

void Game::UpdatePlay()
{
    m_Player.UpdatePlayer();

    CheckItem();

    UpdatePhysics();

    UpdateCamera();
}

void Game::InputPlay()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) && m_ItemToAssign != nullptr)
    {
        int slotIndex = -1;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            slotIndex = 0;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            slotIndex = 1;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            slotIndex = 2;
        }

        if (slotIndex != -1)
        {
            m_Player.SetSlot(slotIndex, m_ItemToAssign->GetItemType());

            auto it = std::find(m_Items.begin(), m_Items.end(), m_ItemToAssign);
            if (it != m_Items.end())
            {
                delete* it;
                m_Items.erase(it);
            }

            m_ItemToAssign = nullptr;
        }
    }
}

void Game::UpdatePhysics()
{
    for (size_t i = 0; i < m_Entities.size(); ++i)
    {
        DynamicEntity* entity = m_Entities[i];

        entity->Move({ entity->GetVelocity().x * m_DeltaTime.asSeconds(), 0 });

        for (Entity& tile : m_Tiles)
        {
            if (Math::CloseEnough(*entity, tile))
            {
                ProcessCollisionX(*entity, tile);
            }
        }

        for (size_t j = i + 1; j < m_Entities.size(); ++j)
        {
            DynamicEntity* other = m_Entities[j];

            if (Math::CloseEnough(*entity, *other))
            {
                ProcessCollisionX(*entity, *other);
            }
        }

        entity->SetGrounded(false);

        sf::Vector2f currentVelocity = entity->GetVelocity();
        currentVelocity.y += Constant::Physics::k_Gravity * m_DeltaTime.asSeconds();

        if (currentVelocity.y > Constant::Physics::k_Max_Speed_Fall)
        {
            currentVelocity.y = Constant::Physics::k_Max_Speed_Fall;
        }
        entity->SetVelocity(currentVelocity);

        entity->Move({ 0, entity->GetVelocity().y * m_DeltaTime.asSeconds() });

        for (Entity & tile : m_Tiles)
        {
            if (Math::CloseEnough(*entity, tile))
            {
                ProcessCollisionY(*entity, tile);
            }
        }

        for (size_t j = i + 1; j < m_Entities.size(); ++j)
        {
            DynamicEntity* other = m_Entities[j];
            
            if (Math::CloseEnough(*entity, *other))
            {
                ProcessCollisionY(*entity, *other);
            }
        }
    }
}

void Game::ProcessCollisionX(DynamicEntity& entity, Entity& tile)
{
    sf::Vector2f overlap = Math::Overlap(entity, tile);

    if (overlap.x > 0.0f && overlap.y > 0.1f && overlap.y > overlap.x)
    {
        if (entity.GetPosition().x < tile.GetPosition().x)
        {
            entity.Move(sf::Vector2f(-overlap.x, 0));
        }
        else
        {
            entity.Move(sf::Vector2f(overlap.x, 0));
        }
    }
}

void Game::ProcessCollisionX(DynamicEntity& entity, DynamicEntity& other)
{
    sf::Vector2f overlap = Math::Overlap(entity, other);

    if (overlap.x > 0.0f && overlap.y > 0.1f && overlap.y > overlap.x)
    {
        if (entity.GetPosition().x < other.GetPosition().x)
        {
            entity.Move(sf::Vector2f(-overlap.x / 2.0f, 0.0f));
            other.Move(sf::Vector2f(overlap.x / 2.0f, 0.0f));
        }
        else
        {
            entity.Move(sf::Vector2f(overlap.x / 2.0f, 0.0f));
            other.Move(sf::Vector2f(-overlap.x / 2.0f, 0.0f));
        }
    }
}

void Game::ProcessCollisionY(DynamicEntity& entity, Entity& tile)
{
    sf::Vector2f overlap = Math::Overlap(entity, tile);

    if (overlap.x > 0.1f && overlap.y > 0.0f && overlap.x > overlap.y)
    {
        if (entity.GetPosition().y < tile.GetPosition().y)
        {
            entity.Move(sf::Vector2f(0.0f, -overlap.y));

            entity.SetGrounded(true);

            sf::Vector2f velocity = entity.GetVelocity();
            velocity.y = 0.0f;
            velocity.x = 0.0f;

            entity.SetVelocity(velocity);
        }
        else
        {
            entity.Move(sf::Vector2f(0.0f, overlap.y));

            sf::Vector2f velocity = entity.GetVelocity();
            if (velocity.y < 0.0f)
            {
                velocity.y = 0.0f;
                entity.SetVelocity(velocity);
            }
        }
    }
}

void Game::ProcessCollisionY(DynamicEntity& entity, DynamicEntity& other)
{
    sf::Vector2f overlap = Math::Overlap(entity, other);

    if (overlap.x > 0.1f && overlap.y > 0.0f && overlap.x > overlap.y)
    {
        DynamicEntity* top = nullptr;
        DynamicEntity* bottom = nullptr;

        if (entity.GetPosition().y < other.GetPosition().y)
        {
            top = &entity;
            bottom = &other;
        }
        else
        {
            top = &other;
            bottom = &entity;
        }

        if (bottom->GetIsGrounded())
        {
            top->Move(sf::Vector2f(0.0f, -overlap.y));
        }
        else
        {
            bottom->Move(sf::Vector2f(0.0f, overlap.y / 2.0f));
            top->Move(sf::Vector2f(0.0f, -overlap.y / 2.0f));
        }

        top->SetGrounded(true);
        sf::Vector2f topVelocity = top->GetVelocity();
        topVelocity.y = 0.0f;
        top->SetVelocity(topVelocity);

        sf::Vector2f bottomVelocity = bottom->GetVelocity();
        if (bottomVelocity.y < 0.0f)
        {
            bottomVelocity.y = 0.0f;
            bottom->SetVelocity(bottomVelocity);
        }
    }
}

void Game::CheckItem()
{
    m_ItemToAssign = nullptr;

    for (ItemEntity* item : m_Items)
    {
        sf::Vector2f overlap = Math::Overlap(m_Player, *item);

        if (overlap.x > 0.0f && overlap.y > 0.0f)
        {
            m_ItemToAssign = item;
            break;
        }
    }
}

void Game::DrawAssignBubble()
{
    sf::RectangleShape bubble({ 150.f, 50.f });
    bubble.setFillColor(sf::Color::White);

    bubble.setPosition({ m_Player.GetPosition().x - 75.f, m_Player.GetPosition().y - 120.f });
    m_Window.draw(bubble);

    for (int i = 0; i < 3; ++i)
    {
        ItemEntity::ItemType type = m_Player.GetSlot(i);

        if (type != ItemEntity::ItemType::None)
        {
            sf::Sprite icon(m_TextureMap);

            switch (type) {
            case ItemEntity::ItemType::MoveLeft:
                icon.setTextureRect(sf::IntRect({ 48, 32 }, { 16, 16 }));
                break;
            case ItemEntity::ItemType::MoveRight:
                icon.setTextureRect(sf::IntRect({ 16, 32 }, { 16, 16 }));
                break;
            case ItemEntity::ItemType::Jump:
                icon.setTextureRect(sf::IntRect({ 0, 32 }, { 16, 16 }));
                break;
            default:
                break;
            }

            icon.setScale({ 2.0f, 2.0f });
            icon.setPosition({ bubble.getPosition().x + 10.f + (i * 45.f), bubble.getPosition().y + 9.f });

            m_Window.draw(icon);
        }
    }
}

void Game::UpdateCamera()
{
    float distanceX = m_Player.GetPosition().x - m_Camera.getCenter().x;
    float distanceY = m_Player.GetPosition().y - m_Camera.getCenter().y;

    if (abs(distanceX) > 0)
    {
        sf::Vector2f newPosition = { distanceX * 2.0f * m_DeltaTime.asSeconds() , 0.0f };

        m_Camera.setCenter(m_Camera.getCenter() + newPosition);
    }

    if (abs(distanceY) > 0)
    {
        sf::Vector2f newPosition = { 0.0f , distanceY * 2.0f * m_DeltaTime.asSeconds() };

        m_Camera.setCenter(m_Camera.getCenter() + newPosition);
    }
}

void Game::UpdateLevelEditor()
{
}

void Game::InputLevelEditor()
{
    if (m_ScrollInput == Scroll::Up)
    {
        m_Index++;
        int size = m_TilesOptions.size();

        if (m_Index >= size)
        {
            m_Index = 0;
        }
    }
    else if (m_ScrollInput == Scroll::Down)
    {
        m_Index--;
        if (m_Index < 0)
        {
            m_Index = m_TilesOptions.size() - 1;
        }
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        m_Camera.move({ -0.5f, 0.0f });
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        m_Camera.move({ 0.5f, 0.0f });
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        m_Camera.move({ 0.0f, -0.5f });
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        m_Camera.move({ 0.0f, 0.5f });
    }

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
    {
        sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);

        CreateItem(m_Window.mapPixelToCoords(mousePosition));
    }
    else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
    {
        sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);
        
        CreateTile(m_Window.mapPixelToCoords(mousePosition));
    }

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
    {
        sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);

        DeleteItem(m_Window.mapPixelToCoords(mousePosition));
    }
    else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
    {
        sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);

        DeleteTile(m_Window.mapPixelToCoords(mousePosition));
    }


    

    
}


void Game::CreateTile(const sf::Vector2f& position)
{
    CreateTile(position, m_AvailableIds[m_Index]);
}

void Game::CreateTile(const sf::Vector2f& position, int index)
{
    float x = Math::MousePosition(position.x);
    float y = Math::MousePosition(position.y);

    sf::Sprite tile = m_TilesOptions.at(index);
    tile.setPosition({ x, y });

    for (size_t i = 0; i < m_Tiles.size(); ++i)
    {
        if (m_Tiles[i].GetPosition() == tile.getPosition())
        {
            m_Tiles[i] = m_Tiles.back();
            m_Tiles.pop_back();
            break;
        }
    }

    Entity& newTile = m_Tiles.emplace_back(m_TextureMap);
    newTile.SetSprite(tile);
    newTile.SetRectangle(Constant::Sprite::k_Sprite_Size);
    newTile.SetTextureNumber(index);
}

void Game::DeleteTile(const sf::Vector2f& position)
{
    float x = Math::MousePosition(position.x);
    float y = Math::MousePosition(position.y);

    sf::Vector2f tilePosition({ x, y });

    for (size_t i = 0; i < m_Tiles.size(); ++i)
    {
        if (m_Tiles[i].GetPosition() == tilePosition)
        {
            m_Tiles[i] = m_Tiles.back();
            m_Tiles.pop_back();
            break;
        }
    }
}

ItemEntity::ItemType Game::CalculateItemType(int index) const
{
    auto it = m_ActionMap.find(index);

    if (it != m_ActionMap.end()) {
        return it->second;
    }

    return ItemEntity::ItemType::None;
}

void Game::CreateItem(const sf::Vector2f& position)
{
    CreateItem(position, m_AvailableIds[m_Index]);
}

void Game::CreateItem(const sf::Vector2f& position, int index)
{
    float x = Math::MousePosition(position.x);
    float y = Math::MousePosition(position.y);

    sf::Sprite item = m_TilesOptions.at(index);
    item.setPosition({ x, y });

    for (size_t i = 0; i < m_Items.size(); ++i)
    {
        if (m_Items[i]->GetPosition() == item.getPosition())
        {
            delete m_Items[i];

            m_Items[i] = m_Items.back();
            m_Items.pop_back();
            break;
        }
    }

    ItemEntity::ItemType type = CalculateItemType(index);

    ItemEntity* newItem = new ItemEntity(m_TextureMap, type);

    newItem->SetSprite(item);
    newItem->SetRectangle(Constant::Sprite::k_Item_Size);
    newItem->SetOrigin(Constant::Sprite::k_Sprite_Origin);
    newItem->SetTextureNumber(index);

    m_Items.push_back(newItem);
}

void Game::DeleteItem(const sf::Vector2f& position)
{
    float x = Math::MousePosition(position.x);
    float y = Math::MousePosition(position.y);

    sf::Vector2f itemPosition({ x, y });

    for (size_t i = 0; i < m_Items.size(); ++i)
    {
        if (m_Items[i]->GetPosition() == itemPosition)
        {
            delete m_Items[i];

            m_Items[i] = m_Items.back();
            m_Items.pop_back();
            break;
        }
    }
}


void Game::SaveLevel(const std::string& filepath)
{
    std::ofstream file(filepath);

    if (!file.is_open())
    {
        std::cerr << "Errore file " << filepath << " non presente \n";
        return;
    }

    for (Entity& tile : m_Tiles)
    {
        file << "Tiles" << " "
            << tile.GetData().textureNumber << " "
            << tile.GetPosition().x << " "
            << tile.GetPosition().y << "\n";
    }

    for (ItemEntity* item : m_Items)
    {
        file << "Item" << " "
            << item->GetData().textureNumber << " "
            << item->GetPosition().x << " "
            << item->GetPosition().y << "\n";
    }

    file.close();
}

void Game::LoadLevel(const std::string& filepath)
{
    std::ifstream file(filepath);

    if (!file.is_open())
    {
        std::cerr << "Errore file " << filepath << " non presente \n";
        return;
    }

    std::string type;
    int id;
    float x;
    float y;

    while (file >> type >> id >> x >> y)
    {
        if (type == "Tiles")
        {
            CreateTile({ x, y }, id);
        }
        if (type == "Item")
        {
            CreateItem({ x, y }, id);
        }
    }
}


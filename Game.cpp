
#include <cmath>
#include <algorithm>
#include <iostream>
#include <string>
#include "Game.h"
#include "Math.h"


Game::Game() :
    m_Mode(GameMode::Play),
    m_Window(sf::VideoMode({ 1920, 1070 }), "Title"),
    m_TextureMap("Images/TileMap.png"),
    m_Player(m_TextureMap),
    m_TileTest(m_TextureMap),
    m_PlayerMovementDirection(0.0f, 0.0f),
    m_ScrollInput(Scroll::None),
    m_IndexTile(0)
    
{
    m_Player.SetTextureRect(sf::IntRect({ 0, 0 }, { 16, 16 }));
    m_Player.SetScale(Constant::Sprite::k_Sprite_Scale);
    m_Player.SetPosition(sf::Vector2f(960, 560));
    m_Player.SetOrigin(Constant::Sprite::k_Sprite_Origin);
    m_Player.SetRectangle(Constant::Sprite::k_Player_Size);
    
    m_Camera.setSize(sf::Vector2f(m_Window.getSize()));
    m_Camera.setCenter(m_Player.GetPosition());

    //
    m_TileTest.SetTextureRect(sf::IntRect({ 0, 16 }, { 16, 16 }));
    m_TileTest.SetScale(Constant::Sprite::k_Sprite_Scale);
    m_TileTest.SetPosition(sf::Vector2f(860, 560));
    m_TileTest.SetOrigin(Constant::Sprite::k_Sprite_Origin);
    m_TileTest.SetRectangle(Constant::Sprite::k_Sprite_Size);
    //

    m_Entities.push_back(&m_Player);
    m_Entities.push_back(&m_TileTest);

    for (int x = 1; x < 4; ++x)
    {
        for (int y = 0; y < 4; ++y)
        {
            sf::Sprite tile(m_TextureMap);
            tile.setTextureRect(sf::IntRect({ y * 16, x * 16 }, { 16, 16 }));
            tile.setScale(Constant::Sprite::k_Sprite_Scale);
            tile.setOrigin(Constant::Sprite::k_Sprite_Origin);
            m_TilesOptions.push_back(tile);
        }
    }

    LoadLevel("Levels/level1.txt");
}

void Game::Run()
{
    sf::Clock clock;

    while (m_Window.isOpen())
    {
        m_DeltaTime = clock.restart();

        GeneralInput();

        switch (m_Mode)
        {
        case GameMode::Play:
            UpdatePlay();
            break;
        case GameMode::LevelEditor:
            UpdateLevelEditor();
            break;
        }

        Draw();
    }

    SaveLevel("Levels/level1.txt");
}

void Game::Draw()
{
    m_Window.clear();

    for (const Entity& entity : m_Tiles)
    {
        m_Window.draw(entity);
    }

    m_Window.setView(m_Camera);
    m_Window.draw(m_Player);
    m_Window.draw(m_TileTest);

    if (m_Mode == GameMode::LevelEditor)
    {
        DrawLevelEditor();
    }

    m_Window.display();
}

void Game::DrawLevelEditor()
{
    sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);
    m_TilesOptions[m_IndexTile].setPosition(m_Window.mapPixelToCoords(mousePosition));

    m_Window.draw(m_TilesOptions[m_IndexTile]);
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
    sf::Vector2f currentVelocity = m_Player.GetVelocity();

    currentVelocity.x = m_PlayerMovementDirection.x * Constant::Physics::k_Speed;

    m_Player.SetVelocity(currentVelocity);
    UpdatePhysics();

    m_Camera.setCenter(m_Player.GetPosition());
}

void Game::InputPlay()
{
    PlayerMovement(); 
}

void Game::PlayerMovement()
{
    m_PlayerMovementDirection = sf::Vector2f(0.0f, 0.0f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        m_PlayerMovementDirection += sf::Vector2f(-1.0f, 0.0f);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        m_PlayerMovementDirection += sf::Vector2f(1.0f, 0.0f);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) && m_Player.GetIsGrounded())
    {  
        sf::Vector2f velocity = m_Player.GetVelocity();
        m_Player.SetVelocity({ velocity.x , -Constant::Physics::k_Player_Jump });
        m_Player.SetGrounded(false);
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
            ProcessCollisionX(*entity, tile);
        }

        for (size_t j = i + 1; j < m_Entities.size(); ++j)
        {
            DynamicEntity* other = m_Entities[j];
            ProcessCollisionX(*entity, *other);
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
            ProcessCollisionY(*entity, tile);
        }

        for (size_t j = i + 1; j < m_Entities.size(); ++j)
        {
            DynamicEntity* other = m_Entities[j];
            ProcessCollisionY(*entity, *other);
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

void Game::UpdateLevelEditor()
{
}

void Game::InputLevelEditor()
{
    if (m_ScrollInput == Scroll::Up)
    {
        m_IndexTile++;
        int size = m_TilesOptions.size();

        if (m_IndexTile >= size)
        {
            m_IndexTile = 0;
        }
    }
    else if (m_ScrollInput == Scroll::Down)
    {
        m_IndexTile--;
        if (m_IndexTile < 0)
        {
            m_IndexTile = m_TilesOptions.size() - 1;
        }
    }

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
    {
        sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);
        
        CreateTile(m_Window.mapPixelToCoords(mousePosition));
    }

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
    {
        sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);

        DeleteTile(m_Window.mapPixelToCoords(mousePosition));
    }
}


void Game::CreateTile(const sf::Vector2f& position)
{
    CreateTile(position, m_IndexTile);
}

void Game::CreateTile(const sf::Vector2f& position, int index)
{
    float x = Math::MousePosition(position.x);
    float y = Math::MousePosition(position.y);

    sf::Sprite tile = m_TilesOptions[index];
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
        file << tile.GetData().textureNumber << " "
            << tile.GetPosition().x << " "
            << tile.GetPosition().y << "\n";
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

    int id;
    float x;
    float y;

    while (file >> id >> x >> y)
    {
        CreateTile({ x, y }, id);
    }
}

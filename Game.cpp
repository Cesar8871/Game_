
#include <cmath>
#include <algorithm>
#include <iostream>
#include <string>
#include <SFML/Graphics/RectangleShape.hpp>
#include <algorithm>
#include "Game.h"
#include "Math.h"


Game::Game() :
    m_Mode(GameMode::Play),
    m_Window(sf::VideoMode({ 1920, 1080 }), "Title"),
    m_TextureMap("Images/TileMap.png"),
    m_Player(m_TextureMap),
    m_ScrollInput(Scroll::None),
    m_Index(0)
    
{
    m_Player.SetTextureRect(sf::IntRect({ 0, 0 }, { 16, 16 }));
    m_Player.SetScale(Constant::Sprite::k_Sprite_Scale);
    m_Player.SetPosition(sf::Vector2f(120, 1020));
    m_Player.SetOrigin(Constant::Sprite::k_Sprite_Origin);
    m_Player.SetRectangle(Constant::Sprite::k_Player_Size);

    m_Player.SetSlot(0, ItemEntity::ItemType::MoveLeft);
    m_Player.SetSlot(1, ItemEntity::ItemType::Jump);
    m_Player.SetSlot(2, ItemEntity::ItemType::MoveRight);
    
    m_Camera.setSize(sf::Vector2f(m_Window.getSize()));
    m_Camera.setCenter({ floor(m_Player.GetPosition().x), floor(m_Player.GetPosition().y) });

    //
    std::unique_ptr<DynamicEntity> TileTest = std::make_unique<DynamicEntity> (m_TextureMap);

    TileTest->SetTextureRect(sf::IntRect({ 0, 16 }, { 16, 16 }));
    TileTest->SetScale(Constant::Sprite::k_Sprite_Scale);
    TileTest->SetPosition(sf::Vector2f(200, 1020));
    TileTest->SetOrigin(Constant::Sprite::k_Sprite_Origin);
    TileTest->SetRectangle(Constant::Sprite::k_Sprite_Size);

    m_Entities.push_back(std::move(TileTest));
    //

    if (!m_Font.openFromFile("Font/Monaco.ttf"))
    {
        std::cerr << "Errore: impossibile caricare il font!" << "\n";
    }


    for (int x = 1; x < 3; ++x)
    {
        for (int y = 0; y < 8; ++y)
        {
            int Id = (x * 100) + y;

            if (Id == 205)
            {
                Id = 900;
            }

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

    LoadLevel("Levels/level.txt");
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

        //std::cout << m_Player.GetPosition().x << " " << m_Player.GetPosition().y << ", ";

        //sf::Vector2i mousePosition = sf::Mouse::getPosition(m_Window);

        //std::cout << mousePosition.x << " " << mousePosition.y << ", ";

    }
}

void Game::Draw()
{
    m_Window.setView(m_Camera);

    m_Window.clear();

    m_Window.draw(m_TileMap);

    m_Window.setView(m_Camera);

    m_Window.draw(m_Player);

    for (auto &entity : m_Entities)
    {
        m_Window.draw(*entity);
    }

    if (m_Mode == GameMode::LevelEditor)
    {
        DrawLevelEditor();
    }

    if (m_ItemToAssign.first != ItemEntity::ItemType::None && m_Mode == GameMode::Play) 
    {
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

    Room room = m_Rooms[m_IndexRoom];
    int width = room.GetWidth();
    int height = room.GetHeight();

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            int index = x + y * width;
            int tileId = room.GetLevelArray()[index];

            if (tileId >= 900)
            {
                int destinationRoom = tileId - 900;

                sf::Vector2f position(x * 80.0f, y * 80.0f);

                sf::RectangleShape overlay(sf::Vector2f(80.0f, 80.0f));
                overlay.setPosition(position);
                overlay.setFillColor(sf::Color(255, 255, 0, 128));
                m_Window.draw(overlay);

                sf::Text text(m_Font);
                text.setString(std::to_string(destinationRoom));
                text.setCharacterSize(40);
                text.setFillColor(sf::Color::Black);

                text.setPosition(sf::Vector2f(position.x + 20.0f, position.y + 15.0f));

                m_Window.draw(text);
            }
        }
    }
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

        if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            sf::FloatRect visibleArea(
                { 0.f, 0.f },
                { static_cast<float>(resized->size.x), static_cast<float>(resized->size.y) }
            );
            m_Window.setView(sf::View(visibleArea));
        }
        
        if (const auto* scroll = event->getIf<sf::Event::MouseWheelScrolled>())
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

    m_ItemToAssign.first = ItemEntity::ItemType::None;

    UpdatePhysics(m_Player, 0);

    for (size_t i = 0; i < m_Entities.size(); ++i)
    {
        auto& entity = m_Entities[i];

        UpdatePhysics(*entity, i);
    }

    std::erase_if(m_Entities, [](auto& e) { return !e->GetData().isAlive; });

    UpdateCamera();
}

void Game::InputPlay()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) && m_ItemToAssign.first != ItemEntity::ItemType::None)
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
            m_Player.SetSlot(slotIndex, m_ItemToAssign.first);

            m_ItemToAssign.first = ItemEntity::ItemType::None;

            DeleteTile(m_ItemToAssign.second);
        }
    }
}

void Game::UpdatePhysics(DynamicEntity& entity, int indexFor)
{
    entity.Move({ entity.GetVelocity().x * m_DeltaTime.asSeconds(), 0 });


    BlocksCollision(entity, CollisionMode::Horizontal, indexFor);


    entity.SetGrounded(false);

    sf::Vector2f currentVelocity = entity.GetVelocity();
    currentVelocity.y += Constant::Physics::k_Gravity * m_DeltaTime.asSeconds();

    if (currentVelocity.y > Constant::Physics::k_Max_Speed_Fall)
    {
        currentVelocity.y = Constant::Physics::k_Max_Speed_Fall;
    }

    entity.SetVelocity(currentVelocity);

    entity.Move({ 0, entity.GetVelocity().y * m_DeltaTime.asSeconds() });

    BlocksCollision(entity, CollisionMode::Vertical, indexFor);

    BlocksCollision(entity, CollisionMode::Object, -1);
    
}

void Game::BlocksCollision(DynamicEntity& entity, CollisionMode axis, int indexFor)
{
    sf::Vector2f positionE = { entity.GetPosition().x, entity.GetPosition().y };

    Room room = m_Rooms[m_IndexRoom];

    int width = room.GetWidth();

    int height = room.GetHeight();

    if (positionE.x < 0 || positionE.x + 40.0f > width * 80.0f || positionE.y < 0 || positionE.y + 40.0f > height * 80.0f)
    {
        return;
    }

    float offsetX = 0.0f;
    float offsetY = 0.0f;

    if (axis == CollisionMode::Horizontal)
    {
        offsetY = 1.0f;
    }
    else if (axis == CollisionMode::Vertical)
    {
        offsetX = 1.0f;
    }
    else
    {
        offsetX = 1.0f;
        offsetY = 1.0f;
    }

    int columnL = floor((positionE.x + offsetX - entity.GetData().width / 2) / 80.0f);
    int columnR = floor((positionE.x - offsetX + entity.GetData().width / 2) / 80.0f);
    int rowT = floor((positionE.y + offsetY - entity.GetData().height / 2) / 80.0f);
    int rowB = floor((positionE.y - offsetY + entity.GetData().height / 2) / 80.0f);

    if (columnL < 0 || columnR > width - 1 || rowT < 0 || rowB > height - 1)
    {
        return;
    }

    bool collisionProcessed = false;
    bool isAlive = entity.GetData().isAlive;

    for (int r = rowT; r <= rowB && collisionProcessed == false && isAlive == true; ++r)
    {
        for (int c = columnL; c <= columnR; ++c)
        {
            int index = c + r * width;

            int tile = room.GetLevelArray()[index];

            if (axis != CollisionMode::Object)
            {
                if (tile < 200)
                {
                    if (axis == CollisionMode::Horizontal)
                    {
                        ProcessCollisionX(entity, c);
                        collisionProcessed = true;
                        break;
                    }
                    else
                    {
                        ProcessCollisionY(entity, r);
                        collisionProcessed = true;
                        break;
                    }
                }
            }
            else
            {
                if (tile >= 200 && tile < 203 && dynamic_cast<Player*>(&entity) != nullptr && m_ItemToAssign.first == ItemEntity::ItemType::None)
                {
                    m_ItemToAssign.first = m_ActionMap[tile];
                    m_ItemToAssign.second = { c * 80.0f, r * 80.0f };
                }

                if (tile == 204)
                {
                    if (dynamic_cast<Player*>(&entity))
                    {
                        sf::Vector2f position = { c * 80.f, r * 80.0f + 60.0f };

                        SpikeCollision(position);

                        continue;
                    }

                    else
                    {
                        entity.SetIsAlive(false);
                        isAlive = false;
                        break;
                    }
                }

                if (tile >= 900 && dynamic_cast<Player*>(&entity))
                {
                    m_IndexRoom = tile - 900;

                    m_TileMap.Load(m_Rooms[m_IndexRoom].GetLevelArray().data(), m_Rooms[m_IndexRoom].GetWidth(), m_Rooms[m_IndexRoom].GetHeight());

                    m_TileMap.setScale({ 5.0f, 5.0f });
                }
            }
        }
    }

    if (indexFor != -1 && isAlive == true)
    {
        for (size_t j = indexFor; j < m_Entities.size(); ++j)
        {
            auto other = m_Entities[j].get();

            if (other != &entity && Math::CloseEnough(entity, *other))
            {
                if (axis == CollisionMode::Horizontal)
                {
                    ProcessCollisionX(entity, *other);
                }
                else
                {
                    ProcessCollisionY(entity, *other);
                }
            }
        }
    }
}



void Game::NewPositionPlayer(int oldIndex, int newIndex)
{
    for (int i = 0; i < m_Rooms[m_IndexRoom].GetLevelArray().size(); ++i)
    {
        if (m_Rooms[m_IndexRoom].GetLevelArray()[i] == oldIndex + 900)
        {
            int gridX = i % m_Rooms[m_IndexRoom].GetWidth();
            int gridY = i / m_Rooms[m_IndexRoom].GetWidth();
        }
    }
}

void Game::ProcessCollisionX(DynamicEntity& entity, int column)
{
    if (entity.GetVelocity().x > 0.0f)
    { 
        entity.SetPosition(sf::Vector2f(column * 80.0f - entity.GetData().width / 2, entity.GetPosition().y));
    }

    if (entity.GetVelocity().x < 0.0f)
    {
        entity.SetPosition(sf::Vector2f(column * 80.0f + 80.0f + entity.GetData().width / 2, entity.GetPosition().y));
    }

    entity.SetVelocity({ 0.0f, entity.GetVelocity().y });
}

void Game::ProcessCollisionY(DynamicEntity& entity, int row)
{
    if (entity.GetVelocity().y > 0.0f)
    {
        entity.SetPosition(sf::Vector2f(entity.GetPosition().x, row * 80.0f - entity.GetData().height / 2));

        entity.SetGrounded(true);
    }

    if (entity.GetVelocity().y < 0.0f)
    {
        entity.SetPosition(sf::Vector2f(entity.GetPosition().x, row * 80.0f + 80.0f + entity.GetData().height / 2));
    }

    entity.SetVelocity({ entity.GetVelocity().x, 0.0f });
}

void Game::ProcessCollisionX(DynamicEntity& entity, DynamicEntity& other)
{
    sf::Vector2f overlap = Math::Overlap(entity, other);

    sf::Vector2f positionO = other.GetPosition();

    int columnL = floor((positionO.x - overlap.x / 2 - other.GetData().width / 2) / 80.0f);
    int columnR = floor((positionO.x + overlap.x / 2 + other.GetData().width / 2) / 80.0f);
    int rowT = floor((positionO.y + 1 - other.GetData().height / 2) / 80.0f);
    int rowB = floor((positionO.y - 1 + other.GetData().height / 2) / 80.0f);

    bool tileDetected = false;

    Room room = m_Rooms[m_IndexRoom];

    if (overlap.x > 0.0f && overlap.y > 0.1f && overlap.y > overlap.x)
    {
        if (entity.GetPosition().x < other.GetPosition().x)
        {
            for (int i = rowT; i <= rowB && tileDetected == false; ++i)
            {
                if (room.GetLevelArray()[columnL + i * room.GetWidth()] < 200)
                {
                    other.SetPosition(sf::Vector2f(columnR * 80.0f - other.GetData().width / 2, other.GetPosition().y));

                    overlap = Math::Overlap(entity, other);

                    entity.Move(sf::Vector2f(-overlap.x, 0.0f));

                    tileDetected = true;
                }
            }

            if (tileDetected == false)
            {
                entity.Move(sf::Vector2f(-overlap.x / 2.0f, 0.0f));
                other.Move(sf::Vector2f(overlap.x / 2.0f, 0.0f));
            }
        }
        else
        {
            for (int i = rowT; i <= rowB && tileDetected == false; ++i)
            {
                if (room.GetLevelArray()[columnL + i * room.GetWidth()] < 200)
                {
                    other.SetPosition(sf::Vector2f(columnL * 80.0f + 80.0f + other.GetData().width / 2, other.GetPosition().y));

                    overlap = Math::Overlap(entity, other);

                    entity.Move(sf::Vector2f(overlap.x, 0.0f));

                    tileDetected = true;
                }
            }

            if (tileDetected == false)
            {
                entity.Move(sf::Vector2f(overlap.x / 2.0f, 0.0f));
                other.Move(sf::Vector2f(-overlap.x / 2.0f, 0.0f));
            }
        }
    }

    entity.SetVelocity({ 0.0f, entity.GetVelocity().y });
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

void Game::SpikeCollision(sf::Vector2f position)
{
    sf::FloatRect spike(position, { 80.0f, 20.0f });

    sf::Vector2f positionP = { m_Player.GetPosition().x - m_Player.GetData().width / 2 , m_Player.GetPosition().y - m_Player.GetData().height / 2 };

    sf::FloatRect player(positionP, {m_Player.GetData().width, m_Player.GetData().height});

    if (player.findIntersection(spike))
    {
        m_Player.SetPosition(m_Rooms[m_IndexRoom].GetSpawn());
    }
}

//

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
        sf::Vector2f newPosition = { floor(distanceX * 2.0f * m_DeltaTime.asSeconds()) , 0.0f };

        m_Camera.setCenter(m_Camera.getCenter() + newPosition);
    }

    if (abs(distanceY) > 0)
    {
        sf::Vector2f newPosition = { 0.0f , floor(distanceY * 2.0f * m_DeltaTime.asSeconds()) };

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
        m_Camera.move({ -1.0f, 0.0f });
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        m_Camera.move({ 1.0f, 0.0f });
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        m_Camera.move({ 0.0f, -1.0f });
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        m_Camera.move({ 0.0f, 1.0f });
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

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L))
    {
        SaveLevel("Levels/level.txt");
    }

    static bool PWasPressed = false;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P))
    {
        if (!PWasPressed)
        {
            m_IndexRoom++;

            m_TileMap.Load(m_Rooms[m_IndexRoom].GetLevelArray().data(), m_Rooms[m_IndexRoom].GetWidth(), m_Rooms[m_IndexRoom].GetHeight());

            m_TileMap.setScale({ 5.0f, 5.0f });
        }

        PWasPressed = true;
    } 
    else
    {
        PWasPressed = false;
    }

    sf::Vector2f mouseP = m_Window.mapPixelToCoords(sf::Mouse::getPosition(m_Window));

    int gridX = static_cast<int>(std::floor(mouseP.x / 80.0f));
    int gridY = static_cast<int>(std::floor(mouseP.y / 80.0f));

    if (gridX >= 0 && gridX < 25 && gridY >= 0 && gridY < 14)
    {
        int arrayIndex = gridX + gridY * 25;

        int tileIndex = m_Rooms[m_IndexRoom].GetLevelArray()[arrayIndex];

        if (tileIndex >= 900)
        {
            static bool keysPressed[10] = { false };

            int pressedDigit = -1;

            for (int i = 0; i <= 9; ++i)
            {
                sf::Keyboard::Key numKey = static_cast<sf::Keyboard::Key>(static_cast<int>(sf::Keyboard::Key::Num0) + i);
                sf::Keyboard::Key numpadKey = static_cast<sf::Keyboard::Key>(static_cast<int>(sf::Keyboard::Key::Numpad0) + i);

                if (sf::Keyboard::isKeyPressed(numKey) || sf::Keyboard::isKeyPressed(numpadKey))
                {
                    if (!keysPressed[i])
                    {
                        pressedDigit = i;
                        keysPressed[i] = true;
                    }
                }
                else
                {
                    keysPressed[i] = false;
                }
            }

            if (pressedDigit != -1)
            {
                int currentRoomId = tileIndex - 900;
                int newRoomId = (currentRoomId * 10) + pressedDigit;

                if (newRoomId > 99)
                {
                    newRoomId = pressedDigit;
                }

                int newId = 900 + newRoomId;

                m_Rooms[m_IndexRoom].SetTile(arrayIndex, newId);
                m_TileMap.SetTile(newId, gridX, gridY);
            }
        }
    }
}

void Game::CreateTile(const sf::Vector2f& position) 
{
    int index = m_AvailableIds[m_Index];

    int gridX = static_cast<int>(std::floor(position.x / 80.0f));
    int gridY = static_cast<int>(std::floor(position.y / 80.0f));

    if (gridX < 0 || gridX >= 25 || gridY < 0 || gridY >= 14)
        return;

    m_TileMap.SetTile(index, gridX, gridY );
    m_Rooms[m_IndexRoom].SetTile(gridX + gridY * 25, index);
}

void Game::DeleteTile(const sf::Vector2f& position)
{
    int gridX = static_cast<int>(std::floor(position.x / 80.0f));
    int gridY = static_cast<int>(std::floor(position.y / 80.0f));

    if (gridX < 0 || gridX >= 25 || gridY < 0 || gridY >= 14)
        return;

    m_TileMap.SetTile(207, gridX, gridY);
    m_Rooms[m_IndexRoom].SetTile(gridX + gridY * 25, 207);
}

void Game::SaveLevel(const std::string& filepath) 
{
    std::ofstream file(filepath);

    if (!file.is_open())
    {
        std::cerr << "Errore file " << filepath << " non presente \n";
        return;
    }

    for (auto& room : m_Rooms)
    {
        file << room.GetWidth() << " " << room.GetHeight() << "\n";

        for (int i = 0; i < room.GetLevelArray().size(); ++i)
        {
            file << room.GetLevelArray()[i] << " ";

            if ((i + 1) % room.GetWidth() == 0)
            {
                file << "\n";
            }
        }

        file << "\n";
        file << "\n";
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

    int width;

    int height;

    while (file >> width >> height)
    {
        std::vector<int> levelArray;

        sf::Vector2f spawn;

        for (int i = 0; i < width * height; ++i)
        {
            file >> id;

            levelArray.push_back(id);

            if (id == 206)
            {
                spawn = { (levelArray.size() - 1) % width * 80.0f + Constant::Sprite::k_Player_Size.x / 2,
                    (levelArray.size() - 1) / width * 80.0f + Constant::Sprite::k_Player_Size.y / 2 };
            }
        }

        Room room(levelArray, width, height);

        room.SetSpawn(spawn);

        m_Rooms.push_back(room);
    }

    file.close();

    m_IndexRoom = 0;

    m_TileMap.Load(m_Rooms[m_IndexRoom].GetLevelArray().data(), m_Rooms[m_IndexRoom].GetWidth(), m_Rooms[m_IndexRoom].GetHeight());

    m_TileMap.setScale({ 5.0f, 5.0f });
}
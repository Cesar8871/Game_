#ifndef TILEMAP_H
#define TILEMAP_H

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <filesystem>

class TileMap : public sf::Drawable, public sf::Transformable
{   
public:
    TileMap();
    ~TileMap() = default;

    bool Load(const int* tiles, unsigned int width, unsigned int height);

    void SetTile(int index, int gridX, int gridY, int width);

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::VertexArray m_vertices;
    sf::Texture m_tileset;
};

namespace Constant
{
    namespace Tile
    {
        inline constexpr sf::Vector2u k_Tile_Size = { 16, 16 };
    }
}

#endif

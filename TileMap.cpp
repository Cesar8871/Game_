#include "TileMap.h"

TileMap::TileMap() :
	m_tileset("Images/TileMap.png")
{
}

bool TileMap::Load(const int* tiles, unsigned int width, unsigned int height)
{
    m_vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
    m_vertices.resize(width * height * 6);

    for (unsigned int i = 0; i < height; ++i)
    {
        for (unsigned int j = 0; j < width; ++j)
        {
            int tileNumber = tiles[j + i * width];

            if (tileNumber >= 900 || tileNumber == 206)
            {
                tileNumber = 207;
            }

            const int tu = tileNumber % 100;
            const int tv = tileNumber / 100;

            sf::Vertex* triangles = &m_vertices[(j + i * width) * 6];

            triangles[0].position = sf::Vector2f(j * Constant::Tile::k_Tile_Size.x, i * Constant::Tile::k_Tile_Size.y);
            triangles[1].position = sf::Vector2f((j + 1) * Constant::Tile::k_Tile_Size.x, i * Constant::Tile::k_Tile_Size.y);
            triangles[2].position = sf::Vector2f(j * Constant::Tile::k_Tile_Size.x, (i + 1) * Constant::Tile::k_Tile_Size.y);
            triangles[3].position = sf::Vector2f(j * Constant::Tile::k_Tile_Size.x, (i + 1) * Constant::Tile::k_Tile_Size.y);
            triangles[4].position = sf::Vector2f((j + 1) * Constant::Tile::k_Tile_Size.x, i * Constant::Tile::k_Tile_Size.y);
            triangles[5].position = sf::Vector2f((j + 1) * Constant::Tile::k_Tile_Size.x, (i + 1) * Constant::Tile::k_Tile_Size.y);

            triangles[0].texCoords = sf::Vector2f(tu * Constant::Tile::k_Tile_Size.x, tv * Constant::Tile::k_Tile_Size.y);
            triangles[1].texCoords = sf::Vector2f((tu + 1) * Constant::Tile::k_Tile_Size.x, tv * Constant::Tile::k_Tile_Size.y);
            triangles[2].texCoords = sf::Vector2f(tu * Constant::Tile::k_Tile_Size.x, (tv + 1) * Constant::Tile::k_Tile_Size.y);
            triangles[3].texCoords = sf::Vector2f(tu * Constant::Tile::k_Tile_Size.x, (tv + 1) * Constant::Tile::k_Tile_Size.y);
            triangles[4].texCoords = sf::Vector2f((tu + 1) * Constant::Tile::k_Tile_Size.x, tv * Constant::Tile::k_Tile_Size.y);
            triangles[5].texCoords = sf::Vector2f((tu + 1) * Constant::Tile::k_Tile_Size.x, (tv + 1) * Constant::Tile::k_Tile_Size.y);
        }
    }

    return true;
}

void TileMap::SetTile(int index, int gridX, int gridY, int width)
{
    sf::Vertex* triangles = &m_vertices[(gridX + gridY * width) * 6];

    triangles[0].position = sf::Vector2f(gridX * Constant::Tile::k_Tile_Size.x, gridY * Constant::Tile::k_Tile_Size.y);
    triangles[1].position = sf::Vector2f((gridX + 1) * Constant::Tile::k_Tile_Size.x, gridY * Constant::Tile::k_Tile_Size.y);
    triangles[2].position = sf::Vector2f(gridX * Constant::Tile::k_Tile_Size.x, (gridY + 1) * Constant::Tile::k_Tile_Size.y);
    triangles[3].position = sf::Vector2f(gridX * Constant::Tile::k_Tile_Size.x, (gridY + 1) * Constant::Tile::k_Tile_Size.y);
    triangles[4].position = sf::Vector2f((gridX + 1) * Constant::Tile::k_Tile_Size.x, gridY * Constant::Tile::k_Tile_Size.y);
    triangles[5].position = sf::Vector2f((gridX + 1) * Constant::Tile::k_Tile_Size.x, (gridY + 1) * Constant::Tile::k_Tile_Size.y);

    int tileNumber = index;

    if (tileNumber >= 900 || tileNumber == 206)
    {
        tileNumber = 207;
    }
    int tu = tileNumber % 100;
    int tv = tileNumber / 100;

    triangles[0].texCoords = sf::Vector2f(tu * Constant::Tile::k_Tile_Size.x, tv * Constant::Tile::k_Tile_Size.y);
    triangles[1].texCoords = sf::Vector2f((tu + 1) * Constant::Tile::k_Tile_Size.x, tv * Constant::Tile::k_Tile_Size.y);
    triangles[2].texCoords = sf::Vector2f(tu * Constant::Tile::k_Tile_Size.x, (tv + 1) * Constant::Tile::k_Tile_Size.y);
    triangles[3].texCoords = sf::Vector2f(tu * Constant::Tile::k_Tile_Size.x, (tv + 1) * Constant::Tile::k_Tile_Size.y);
    triangles[4].texCoords = sf::Vector2f((tu + 1) * Constant::Tile::k_Tile_Size.x, tv * Constant::Tile::k_Tile_Size.y);
    triangles[5].texCoords = sf::Vector2f((tu + 1) * Constant::Tile::k_Tile_Size.x, (tv + 1) * Constant::Tile::k_Tile_Size.y);
}

void TileMap::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.transform *= getTransform();

    states.texture = &m_tileset;

    target.draw(m_vertices, states);
}

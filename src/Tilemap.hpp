#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Tilemap : public sf::Drawable
{
public:
    // Tile size in pixels (before scaling)
    static constexpr int TileSize = 32;
    // Tileset is 17 columns x 12 rows
    static constexpr int TilesetColumns = 17;

    // Tile types for our map
    enum Tile : char
    {
        Empty = '.',      // No tile (transparent)
        Grass = 'G',      // Grass-topped platform (center)
        GrassL = 'L',     // Grass left edge
        GrassR = 'R',     // Grass right edge
        Dirt = 'D',       // Dirt/underground block
        Stone = 'S',      // Stone/rock block
        Crystal = 'C',    // Decorative crystal (non-solid)
        Spike = 'X',      // Hazard spike
    };

    Tilemap() = default;

    bool loadTileset(const std::string& filename);
    void loadFromStrings(const std::vector<std::string>& mapData, float scale = 2.f);

    // Get tile at world position
    Tile getTileAt(float x, float y) const;

    // Check if a tile is solid (for collision)
    bool isSolid(float x, float y) const;

    // Check if a tile is hazardous
    bool isHazard(float x, float y) const;

    // Get map dimensions in pixels
    sf::Vector2f getSize() const;

    // Get all solid tile bounds for collision
    std::vector<sf::FloatRect> getSolidBounds() const;

    // Get all hazard bounds
    std::vector<sf::FloatRect> getHazardBounds() const;

private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::Texture m_tileset;
    sf::VertexArray m_vertices;
    std::vector<sf::RectangleShape> m_tileShapes;  // For programmatic rendering
    std::vector<std::string> m_mapData;
    float m_scale = 2.f;
    int m_width = 0;
    int m_height = 0;

    // Returns texture rect for a given tile type
    sf::IntRect getTileRect(Tile tile) const;

    // Helper: get rect from grid position (col, row)
    static sf::IntRect gridRect(int col, int row);
};

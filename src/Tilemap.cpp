#include "Tilemap.hpp"

bool Tilemap::loadTileset(const std::string& filename)
{
    return m_tileset.loadFromFile(filename);
}

sf::IntRect Tilemap::gridRect(int col, int row)
{
    return {{col * TileSize, row * TileSize}, {TileSize, TileSize}};
}

void Tilemap::loadFromStrings(const std::vector<std::string>& mapData, float scale)
{
    m_mapData = mapData;
    m_scale = scale;
    m_height = static_cast<int>(mapData.size());
    m_width = 0;
    m_tileShapes.clear();

    // Find the widest row
    for (const auto& row : mapData)
    {
        if (static_cast<int>(row.size()) > m_width)
            m_width = static_cast<int>(row.size());
    }

    // Build vertex array for textured tiles (6 vertices per tile for 2 triangles)
    m_vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
    m_vertices.resize(m_width * m_height * 6);

    float scaledSize = TileSize * m_scale;

    for (int y = 0; y < m_height; ++y)
    {
        for (int x = 0; x < m_width; ++x)
        {
            Tile tile = Empty;
            if (x < static_cast<int>(mapData[y].size()))
                tile = static_cast<Tile>(mapData[y][x]);

            sf::Vertex* quad = &m_vertices[(y * m_width + x) * 6];
            float px = x * scaledSize;
            float py = y * scaledSize;

            // Check if this tile uses the tileset texture
            bool useTexture = (tile == GrassL || tile == Grass || tile == GrassR ||
                               tile == Dirt || tile == Stone);

            if (tile == Empty || !useTexture)
            {
                // Set vertices to zero (invisible) for empty or non-textured tiles
                for (int i = 0; i < 6; ++i)
                {
                    quad[i].position = {0, 0};
                    quad[i].texCoords = {0, 0};
                }

                // Handle non-textured tiles with shapes (Crystal, Spike)
                if (tile == Crystal)
                {
                    sf::RectangleShape shape({scaledSize, scaledSize});
                    shape.setPosition({px, py});
                    shape.setFillColor(sf::Color(100, 180, 255, 180));
                    m_tileShapes.push_back(shape);
                }
                else if (tile == Spike)
                {
                    sf::RectangleShape shape({scaledSize, scaledSize});
                    shape.setPosition({px, py});
                    shape.setFillColor(sf::Color(180, 50, 50));
                    m_tileShapes.push_back(shape);
                }
            }
            else
            {
                // Textured tile
                sf::IntRect texRect = getTileRect(tile);

                // Triangle 1 (top-left, top-right, bottom-left)
                quad[0].position = {px, py};
                quad[1].position = {px + scaledSize, py};
                quad[2].position = {px, py + scaledSize};

                // Triangle 2 (top-right, bottom-right, bottom-left)
                quad[3].position = {px + scaledSize, py};
                quad[4].position = {px + scaledSize, py + scaledSize};
                quad[5].position = {px, py + scaledSize};

                // Texture coordinates
                float tx = static_cast<float>(texRect.position.x);
                float ty = static_cast<float>(texRect.position.y);
                float tw = static_cast<float>(texRect.size.x);
                float th = static_cast<float>(texRect.size.y);

                quad[0].texCoords = {tx, ty};
                quad[1].texCoords = {tx + tw, ty};
                quad[2].texCoords = {tx, ty + th};

                quad[3].texCoords = {tx + tw, ty};
                quad[4].texCoords = {tx + tw, ty + th};
                quad[5].texCoords = {tx, ty + th};
            }
        }
    }
}

Tilemap::Tile Tilemap::getTileAt(float x, float y) const
{
    float scaledSize = TileSize * m_scale;
    int tileX = static_cast<int>(x / scaledSize);
    int tileY = static_cast<int>(y / scaledSize);

    if (tileY < 0 || tileY >= static_cast<int>(m_mapData.size()))
        return Empty;
    if (tileX < 0 || tileX >= static_cast<int>(m_mapData[tileY].size()))
        return Empty;

    return static_cast<Tile>(m_mapData[tileY][tileX]);
}

bool Tilemap::isSolid(float x, float y) const
{
    Tile tile = getTileAt(x, y);
    return tile == Grass || tile == GrassL || tile == GrassR ||
           tile == Dirt || tile == Stone;
}

bool Tilemap::isHazard(float x, float y) const
{
    return getTileAt(x, y) == Spike;
}

sf::Vector2f Tilemap::getSize() const
{
    float scaledSize = TileSize * m_scale;
    return {m_width * scaledSize, m_height * scaledSize};
}

std::vector<sf::FloatRect> Tilemap::getSolidBounds() const
{
    std::vector<sf::FloatRect> bounds;
    float scaledSize = TileSize * m_scale;

    for (int y = 0; y < m_height; ++y)
    {
        for (int x = 0; x < m_width; ++x)
        {
            float px = x * scaledSize;
            float py = y * scaledSize;

            if (isSolid(px, py))
            {
                bounds.push_back({{px, py}, {scaledSize, scaledSize}});
            }
        }
    }
    return bounds;
}

std::vector<sf::FloatRect> Tilemap::getHazardBounds() const
{
    std::vector<sf::FloatRect> bounds;
    float scaledSize = TileSize * m_scale;

    for (int y = 0; y < m_height; ++y)
    {
        for (int x = 0; x < m_width; ++x)
        {
            float px = x * scaledSize;
            float py = y * scaledSize;

            if (isHazard(px, py))
            {
                bounds.push_back({{px, py}, {scaledSize, scaledSize}});
            }
        }
    }
    return bounds;
}

sf::IntRect Tilemap::getTileRect(Tile tile) const
{
    // Using 0-based grid indexing
    // User specified (1-based): L at row 8, col 14; G at row 8, col 15; R at row 8, col 16
    // Convert to 0-based: L at (13, 7), G at (14, 7), R at (15, 7)

    switch (tile)
    {
        case GrassL:
            return gridRect(13, 7);  // Left edge platform

        case Grass:
            return gridRect(14, 7);  // Middle platform

        case GrassR:
            return gridRect(15, 7);  // Right edge platform

        case Dirt:
            // Use a solid dark tile - col 3, row 10 (0-based: 3, 10)
            return gridRect(3, 10);

        case Stone:
            // Use solid area - col 4, row 10
            return gridRect(4, 10);

        default:
            return gridRect(0, 0);
    }
}

void Tilemap::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    // Draw textured tiles
    states.texture = &m_tileset;
    target.draw(m_vertices, states);

    // Draw programmatic shapes (Crystal, Spike, etc.)
    for (const auto& shape : m_tileShapes)
    {
        target.draw(shape);
    }
}

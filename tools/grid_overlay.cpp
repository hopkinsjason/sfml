#include <SFML/Graphics.hpp>

int main()
{
    // Load tileset
    sf::Image tileset;
    if (!tileset.loadFromFile("assets/textures/Tileset.png"))
        return -1;

    // Tileset is 544x384, divided into 17 cols x 12 rows of 32x32 tiles
    const int tileSize = 32;
    const int cols = 17;
    const int rows = 12;

    // Draw grid lines
    sf::Color gridColor(255, 0, 0, 200);  // Red with some transparency

    // Vertical lines
    for (int col = 0; col <= cols; ++col)
    {
        int x = col * tileSize;
        if (x >= tileset.getSize().x) x = tileset.getSize().x - 1;
        for (unsigned int y = 0; y < tileset.getSize().y; ++y)
        {
            tileset.setPixel({static_cast<unsigned int>(x), y}, gridColor);
            if (col > 0 && x > 0)
                tileset.setPixel({static_cast<unsigned int>(x - 1), y}, gridColor);
        }
    }

    // Horizontal lines
    for (int row = 0; row <= rows; ++row)
    {
        int y = row * tileSize;
        if (y >= tileset.getSize().y) y = tileset.getSize().y - 1;
        for (unsigned int x = 0; x < tileset.getSize().x; ++x)
        {
            tileset.setPixel({x, static_cast<unsigned int>(y)}, gridColor);
            if (row > 0 && y > 0)
                tileset.setPixel({x, static_cast<unsigned int>(y - 1)}, gridColor);
        }
    }

    // Add column/row labels by drawing small numbers
    // We'll just save the grid version for now

    if (!tileset.saveToFile("assets/textures/Tileset_grid.png"))
        return -1;

    return 0;
}

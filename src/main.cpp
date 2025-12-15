#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include "Tilemap.hpp"

int main()
{
    const float screenWidth = 1280.f;
    const float screenHeight = 720.f;

    auto window = sf::RenderWindow(sf::VideoMode({static_cast<unsigned>(screenWidth),
                                                   static_cast<unsigned>(screenHeight)}), "JumpOrDie");
    window.setFramerateLimit(60);

    // Load background layers for parallax
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile("assets/textures/Full_bgx32.png"))
        return -1;

    // Enable texture repeating for seamless scrolling
    bgTexture.setRepeated(true);

    sf::Sprite background(bgTexture);
    // Scale to fit screen height, width will tile
    float bgScale = screenHeight / bgTexture.getSize().y;
    background.setScale({bgScale, bgScale});

    // Create tilemap
    Tilemap tilemap;
    if (!tilemap.loadTileset("assets/textures/Tileset.png"))
        return -1;

    // Define a wider level (40 tiles wide = 2560 pixels at 2x scale)
    // . = empty, G = grass, L = grass left, R = grass right, D = dirt, S = stone, C = crystal, X = spike
    std::vector<std::string> level = {
        "........................................",
        "..........LGGR..........................",
        "....LGGR................LGGGGR..........",
        "..........LGR......................LGGR.",
        ".............LGR....LGGR................",
        "........LGGR..............LGGGGGGR......",
        "..............LGGR......................",
        "...C....LGR...........LGGR.......LGGGR..",
        "....................C...................",
        "........LGR...LGGGGR........LGGR....C...",
        "GGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGG",
    };

    tilemap.loadFromStrings(level, 2.f);
    sf::Vector2f mapSize = tilemap.getSize();

    // Get solid tiles for collision
    std::vector<sf::FloatRect> solidTiles = tilemap.getSolidBounds();

    // Simple player (rectangle placeholder)
    sf::RectangleShape player({32.f, 48.f});
    player.setFillColor(sf::Color::Green);
    player.setPosition({200.f, 500.f});

    // Player physics
    sf::Vector2f velocity{0.f, 0.f};
    const float gravity = 800.f;
    const float jumpForce = -550.f;
    const float moveSpeed = 300.f;
    bool onGround = false;

    // Track key states via events (more reliable on macOS)
    bool moveLeft = false;
    bool moveRight = false;

    // Camera view
    sf::View gameView(sf::FloatRect({0.f, 0.f}, {screenWidth, screenHeight}));

    // Fixed view for background (parallax)
    sf::View bgView(sf::FloatRect({0.f, 0.f}, {screenWidth, screenHeight}));

    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Space && onGround)
                {
                    velocity.y = jumpForce;
                    onGround = false;
                }
                if (keyPressed->code == sf::Keyboard::Key::W && onGround)
                {
                    velocity.y = jumpForce;
                    onGround = false;
                }
                if (keyPressed->code == sf::Keyboard::Key::A ||
                    keyPressed->code == sf::Keyboard::Key::Left)
                    moveLeft = true;
                if (keyPressed->code == sf::Keyboard::Key::D ||
                    keyPressed->code == sf::Keyboard::Key::Right)
                    moveRight = true;
            }
            if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>())
            {
                if (keyReleased->code == sf::Keyboard::Key::A ||
                    keyReleased->code == sf::Keyboard::Key::Left)
                    moveLeft = false;
                if (keyReleased->code == sf::Keyboard::Key::D ||
                    keyReleased->code == sf::Keyboard::Key::Right)
                    moveRight = false;
            }
        }

        // Horizontal movement
        velocity.x = 0.f;
        if (moveLeft)
            velocity.x = -moveSpeed;
        if (moveRight)
            velocity.x = moveSpeed;

        // Apply gravity
        velocity.y += gravity * dt;

        // Move player
        player.move(velocity * dt);

        // Collision detection with tilemap
        onGround = false;
        sf::FloatRect playerBounds = player.getGlobalBounds();

        for (const auto& tileBounds : solidTiles)
        {
            if (auto intersection = playerBounds.findIntersection(tileBounds))
            {
                // Determine collision direction
                float overlapLeft = (playerBounds.position.x + playerBounds.size.x) - tileBounds.position.x;
                float overlapRight = (tileBounds.position.x + tileBounds.size.x) - playerBounds.position.x;
                float overlapTop = (playerBounds.position.y + playerBounds.size.y) - tileBounds.position.y;
                float overlapBottom = (tileBounds.position.y + tileBounds.size.y) - playerBounds.position.y;

                // Find smallest overlap
                float minOverlapX = (overlapLeft < overlapRight) ? overlapLeft : -overlapRight;
                float minOverlapY = (overlapTop < overlapBottom) ? overlapTop : -overlapBottom;

                // Resolve collision on the axis with smallest overlap
                if (std::abs(minOverlapX) < std::abs(minOverlapY))
                {
                    // Horizontal collision
                    player.move({-minOverlapX, 0.f});
                    velocity.x = 0.f;
                }
                else
                {
                    // Vertical collision
                    player.move({0.f, -minOverlapY});
                    if (minOverlapY > 0)
                    {
                        // Landing on top
                        velocity.y = 0.f;
                        onGround = true;
                    }
                    else
                    {
                        // Hit ceiling
                        velocity.y = 0.f;
                    }
                }

                // Update bounds after resolution
                playerBounds = player.getGlobalBounds();
            }
        }

        // Keep player in map bounds
        if (player.getPosition().x < 0)
        {
            player.setPosition({0.f, player.getPosition().y});
            velocity.x = 0.f;
        }
        if (player.getPosition().x > mapSize.x - 32.f)
        {
            player.setPosition({mapSize.x - 32.f, player.getPosition().y});
            velocity.x = 0.f;
        }

        // Reset if fallen off screen
        if (player.getPosition().y > mapSize.y + 100.f)
        {
            player.setPosition({200.f, 500.f});
            velocity = {0.f, 0.f};
        }

        // Update camera to follow player
        float cameraX = player.getPosition().x + 16.f;  // Center on player
        float cameraY = screenHeight / 2.f;  // Keep vertical centered (no vertical scrolling for now)

        // Clamp camera to map bounds
        cameraX = std::max(cameraX, screenWidth / 2.f);
        cameraX = std::min(cameraX, mapSize.x - screenWidth / 2.f);

        gameView.setCenter({cameraX, cameraY});

        // Parallax: background moves slower than camera
        // Calculate how far camera has moved from start
        float parallaxFactor = 0.3f;  // Background moves at 30% of camera speed
        float bgOffsetX = (cameraX - screenWidth / 2.f) * parallaxFactor;

        // Set background texture rect to create scrolling effect
        float bgWidth = bgTexture.getSize().x * bgScale;
        int texOffsetX = static_cast<int>(bgOffsetX / bgScale);
        background.setTextureRect(sf::IntRect(
            {texOffsetX, 0},
            {static_cast<int>(screenWidth / bgScale) + 1, static_cast<int>(bgTexture.getSize().y)}
        ));
        background.setPosition({cameraX - screenWidth / 2.f, 0.f});

        // Draw
        window.clear();

        // Draw background with game view (so it moves with parallax)
        window.setView(gameView);
        window.draw(background);

        // Draw game world
        window.draw(tilemap);
        window.draw(player);

        window.display();
    }
}

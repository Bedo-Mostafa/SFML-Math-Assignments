#include <SFML/Graphics.hpp>
#include <cmath>
using namespace sf;

constexpr float PI = 3.14159265359f;

void updatePacMan(ConvexShape& pacman, const Vector2f& center, float radius, float mouthAngle)
{
    float startAngle = mouthAngle;
    float endAngle = 360.f - mouthAngle;

    float startRad = startAngle * PI / 180.f;
    float endRad = endAngle * PI / 180.f;

    const int numPoints = 60;
    pacman.setPointCount(numPoints + 2);
    pacman.setPoint(0, center);

    for (int i = 0; i <= numPoints; ++i)
    {
        float t = static_cast<float>(i) / numPoints;
        float angle = startRad + t * (endRad - startRad);
        float x = center.x + std::cos(angle) * radius;
        float y = center.y + std::sin(angle) * radius;
        pacman.setPoint(i + 1, Vector2f(x, y));
    }
}

int main()
{
    RenderWindow window(VideoMode(800, 600), "Pac-Man Oscillating Mouth");
    window.setFramerateLimit(60);

    ConvexShape pacman;
    pacman.setFillColor(Color::Yellow);
    Vector2f center(400.f, 300.f);
    float radius = 100.f;

    Clock clock;
    float angleSpeed = 20.0f;
    float rotation = 0.f;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
            if (event.type == Event::Closed)
                window.close();

        float t = clock.getElapsedTime().asSeconds();


        float mouthAngle = 20.f + std::sin(t * angleSpeed) * 30.f;

        updatePacMan(pacman, center, radius, mouthAngle);

        // Handle rotation
        if (Keyboard::isKeyPressed(Keyboard::Right)) rotation = 0.f;
        if (Keyboard::isKeyPressed(Keyboard::Up)) rotation = -90.f;
        if (Keyboard::isKeyPressed(Keyboard::Left)) rotation = 180.f;
        if (Keyboard::isKeyPressed(Keyboard::Down)) rotation = 90.f;

        pacman.setOrigin(center);
        pacman.setPosition(center);
        pacman.setRotation(rotation);

        window.clear(Color::Black);
        window.draw(pacman);
        window.display();
    }
}

#include <SFML/Graphics.hpp>
#include <cmath>

const float PI = 3.14159265f;

void updateArc(sf::ConvexShape& shape, const sf::Vector2f& center, float radius, float startAngle, float endAngle)
{
    const int pointCount = 50;
    shape.setPointCount(pointCount + 2);
    shape.setPoint(0, center);

    float angleStep = (endAngle - startAngle) / pointCount;
    for (int i = 0; i <= pointCount; ++i)
    {
        float angle = (startAngle + i * angleStep) * PI / 180.f;
        sf::Vector2f point(center.x + std::cos(angle) * radius, center.y + std::sin(angle) * radius);
        shape.setPoint(i + 1, point);
    }
}

float length(const sf::Vector2f& v)
{
    return std::sqrt(v.x * v.x + v.y * v.y);
}

float dot(const sf::Vector2f& a, const sf::Vector2f& b)
{
    return a.x * b.x + a.y * b.y;
}

float angleBetween(const sf::Vector2f& a, const sf::Vector2f& b)
{
    float cosTheta = dot(a, b) / (length(a) * length(b));
    if (cosTheta > 1) cosTheta = 1;
    if (cosTheta < -1) cosTheta = -1;
    return std::acos(cosTheta) * 180.f / PI;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "FOV Detection");

    sf::CircleShape circleA(30);
    circleA.setFillColor(sf::Color::Cyan);
    circleA.setOrigin(30, 30);
    circleA.setPosition(500, 300);

    sf::CircleShape circleB(30);
    circleB.setFillColor(sf::Color::Yellow);
    circleB.setOrigin(30, 30);
    circleB.setPosition(200, 300);

    float moveSpeed = 200.f;
    float fovRadius = 200.f;
    float fovAngle = 40.f;

    sf::ConvexShape fovCone;
    fovCone.setFillColor(sf::Color(255, 255, 0, 80));

    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        sf::Vector2f posB = circleB.getPosition();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            posB.y -= moveSpeed * dt;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            posB.y += moveSpeed * dt;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            posB.x -= moveSpeed * dt;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            posB.x += moveSpeed * dt;

        circleB.setPosition(posB);

        // Mouse-based direction
        sf::Vector2f mousePos = (sf::Vector2f)sf::Mouse::getPosition(window);
        sf::Vector2f dir = mousePos - posB;
        float mouseAngle = std::atan2(dir.y, dir.x) * 180.f / PI;

        updateArc(fovCone, posB, fovRadius, mouseAngle - fovAngle, mouseAngle + fovAngle);

        // Distance check
        sf::Vector2f toA = circleA.getPosition() - posB;
        float dist = length(toA);

        // Angle check
        sf::Vector2f forward(std::cos(mouseAngle * PI / 180.f), std::sin(mouseAngle * PI / 180.f));
        float angleToA = angleBetween(forward, toA);

        bool inDistance = dist <= fovRadius;
        bool inAngle = angleToA <= fovAngle;

        if (inDistance && inAngle)
            fovCone.setFillColor(sf::Color(255, 0, 0, 100)); // Red when detected
        else
            fovCone.setFillColor(sf::Color(255, 255, 0, 80)); // Yellow otherwise

        window.clear(sf::Color::Black);
        window.draw(fovCone);
        window.draw(circleA);
        window.draw(circleB);
        window.display();
    }

    return 0;
}

#include <SFML/Graphics.hpp>

float dot(const sf::Vector2f& v1, const sf::Vector2f& v2)
{
    return v1.x * v2.x + v1.y * v2.y;
}

sf::Vector2f proj(const sf::Vector2f& v1, const sf::Vector2f& v2)
{
    return (dot(v1, v2) / dot(v2, v2)) * v2;
}

class DraggablePoint {
private:
    bool isDragging = false;

public:
    sf::CircleShape point;

    DraggablePoint(float x, float y)
    {
        point.setRadius(8);
        point.setOrigin(8, 8);
        point.setFillColor(sf::Color::Red);
        point.setPosition(x, y);
    }

    void onBeginDrag(const sf::Vector2f& mousePos)
    {
        isDragging = point.getGlobalBounds().contains(mousePos);
    }

    void drag(const sf::Vector2f& mousePos)
    {
        if (isDragging)
            point.setPosition(mousePos);
    }

    void endDrag()
    {
        isDragging = false;
    }

    sf::Vector2f getPosition() const
    {
        return point.getPosition();
    }
};

sf::Vector2f reflectPoint(const sf::Vector2f& point, const sf::Vector2f& lineP1, const sf::Vector2f& lineP2)
{
    sf::Vector2f lineVec = lineP2 - lineP1;
    sf::Vector2f pointVec = point - lineP1;
    sf::Vector2f projVec = proj(pointVec, lineVec);
    sf::Vector2f foot = lineP1 + projVec;
    sf::Vector2f reflected = foot - (point - foot);
    return reflected;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "Triangle Reflection");

    // Line points
    DraggablePoint lineP1(150, 100);
    DraggablePoint lineP2(650, 200);

    // Triangle points
    DraggablePoint t1(300, 400);
    DraggablePoint t2(400, 500);
    DraggablePoint t3(500, 400);

    sf::ConvexShape triangle;
    triangle.setPointCount(3);
    triangle.setFillColor(sf::Color(255, 255, 0, 100));

    sf::ConvexShape reflectedTriangle;
    reflectedTriangle.setPointCount(3);
    reflectedTriangle.setFillColor(sf::Color(0, 255, 255, 100));

    sf::VertexArray reflectionLine(sf::Lines, 2);

    while (window.isOpen())
    {
        sf::Vector2f mousePos = (sf::Vector2f)sf::Mouse::getPosition(window);
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed)
            {
                lineP1.onBeginDrag(mousePos);
                lineP2.onBeginDrag(mousePos);
                t1.onBeginDrag(mousePos);
                t2.onBeginDrag(mousePos);
                t3.onBeginDrag(mousePos);
            }

            if (event.type == sf::Event::MouseButtonReleased)
            {
                lineP1.endDrag();
                lineP2.endDrag();
                t1.endDrag();
                t2.endDrag();
                t3.endDrag();
            }
        }

        if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
        {
            lineP1.drag(mousePos);
            lineP2.drag(mousePos);
            t1.drag(mousePos);
            t2.drag(mousePos);
            t3.drag(mousePos);
        }

        reflectionLine[0].position = lineP1.getPosition();
        reflectionLine[1].position = lineP2.getPosition();

        // Update triangle
        triangle.setPoint(0, t1.getPosition());
        triangle.setPoint(1, t2.getPosition());
        triangle.setPoint(2, t3.getPosition());

        // Reflect triangle
        reflectedTriangle.setPoint(0, reflectPoint(t1.getPosition(), lineP1.getPosition(), lineP2.getPosition()));
        reflectedTriangle.setPoint(1, reflectPoint(t2.getPosition(), lineP1.getPosition(), lineP2.getPosition()));
        reflectedTriangle.setPoint(2, reflectPoint(t3.getPosition(), lineP1.getPosition(), lineP2.getPosition()));

        window.clear(sf::Color::Black);
        window.draw(reflectionLine);
        window.draw(triangle);
        window.draw(reflectedTriangle);
        window.draw(lineP1.point);
        window.draw(lineP2.point);
        window.draw(t1.point);
        window.draw(t2.point);
        window.draw(t3.point);
        window.display();
    }

    return 0;
}

#include <SFML/Graphics.hpp>

sf::Color operator*(float s, const sf::Color& color)
{
	return sf::Color(s * color.r, s * color.g, s * color.b, s * color.a);
}

template<class T>
T lerp(T start, T end, float a)
{
	if (a <= 0) return start;
	if (a >= 1) return end;
	return (1 - a) * start + a * end;
}


sf::Vector2f getCubicBezierPoint(const sf::Vector2f& p0, const sf::Vector2f& p1, const sf::Vector2f& p2, const sf::Vector2f& p3, float t)
{
	sf::Vector2f p01 = lerp(p0, p1, t);
	sf::Vector2f p12 = lerp(p1, p2, t);
	sf::Vector2f p23 = lerp(p2, p3, t);

	sf::Vector2f p012 = lerp(p01, p12, t);
	sf::Vector2f p123 = lerp(p12, p23, t);

	return lerp(p012, p123, t);
}

void getBezierCurve(const sf::Vector2f& p0, const sf::Vector2f& p1,
	const sf::Vector2f& p2, const sf::Vector2f& p3, sf::VertexArray& curve)
{
	float t = 0;
	int vertexCount = curve.getVertexCount();
	float deltaT = 1.0f / (vertexCount - 1);

	for (int i = 0; i < vertexCount; i++)
	{
		curve[i].position = getCubicBezierPoint(p0, p1, p2, p3, t);
		curve[i].color = lerp(sf::Color::Yellow, sf::Color::Red, t);
		t += deltaT;
	}
}

class DraggablePoint
{
private:
	bool isDragging;

public:
	sf::CircleShape point;

	DraggablePoint(float x, float y) : point(10), isDragging(false)
	{
		point.setPosition(x, y);
		point.setOrigin(10, 10);
		point.setFillColor(sf::Color::Cyan);
	}

	void onBeginDrag(sf::Vector2f mousePosition)
	{
		isDragging = point.getGlobalBounds().contains(mousePosition);
	}

	void drag(sf::Vector2f mousePosition)
	{
		if (!isDragging) return;
		point.setPosition(mousePosition);
	}

	void endDrag()
	{
		isDragging = false;
	}

	sf::Vector2f getPosition()
	{
		return point.getPosition();
	}
};

int main()
{
	sf::RenderWindow window(sf::VideoMode(900, 600), "Cubic Bezier Curve (4 Points)");
	window.setFramerateLimit(60);

	DraggablePoint p0(100, 500);
	DraggablePoint p1(300, 100);
	DraggablePoint p2(600, 100);
	DraggablePoint p3(800, 500);

	sf::VertexArray lines(sf::LineStrip, 4);
	sf::VertexArray curve(sf::LineStrip, 100);

	sf::CircleShape mover(12);
	mover.setOrigin(12, 12);
	mover.setFillColor(sf::Color::Green);
	mover.setPosition(p0.getPosition());

	bool animate = false;
	sf::Clock clock;
	float duration = 3.f;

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
				p0.onBeginDrag(mousePos);
				p1.onBeginDrag(mousePos);
				p2.onBeginDrag(mousePos);
				p3.onBeginDrag(mousePos);
			}

			if (event.type == sf::Event::MouseButtonReleased)
			{
				p0.endDrag();
				p1.endDrag();
				p2.endDrag();
				p3.endDrag();
			}

			if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space)
			{
				animate = true;
				clock.restart();
			}
		}

		if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
		{
			p0.drag(mousePos);
			p1.drag(mousePos);
			p2.drag(mousePos);
			p3.drag(mousePos);
		}

		// Update curve and control polygon
		lines[0].position = p0.getPosition();
		lines[1].position = p1.getPosition();
		lines[2].position = p2.getPosition();
		lines[3].position = p3.getPosition();

		getBezierCurve(p0.getPosition(), p1.getPosition(), p2.getPosition(), p3.getPosition(), curve);

		if (animate)
		{
			float t = clock.getElapsedTime().asSeconds() / duration;
			if (t > 1.f)
			{
				t = 1.f;
				animate = false;
			}
			mover.setPosition(getCubicBezierPoint(p0.getPosition(), p1.getPosition(), p2.getPosition(), p3.getPosition(), t));
		}

		window.clear();
		window.draw(curve);
		window.draw(lines);
		window.draw(p0.point);
		window.draw(p1.point);
		window.draw(p2.point);
		window.draw(p3.point);
		window.draw(mover);
		window.display();
	}

	return 0;
}

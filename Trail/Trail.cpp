#include <SFML/Graphics.hpp>
#include <vector>
using namespace sf;


Vector2f lerp(const Vector2f& a, const Vector2f& b, float t)
{
	return a + (b - a) * t;
}

int main()
{
	RenderWindow window(VideoMode(800, 600), "Circle Follow with Lerp");
	window.setFramerateLimit(60);

	const int circleCount = 8;
	std::vector<CircleShape> circles(circleCount);

	float radius = 20.f;
	for (int i = 0; i < circleCount; ++i)
	{
		circles[i].setRadius(radius);
		circles[i].setOrigin(radius, radius);
		circles[i].setFillColor(Color(255 - i * 25, 255 - i * 30, 0)); // gradient color
		circles[i].setPosition(400.f, 300.f);
	}

	float smoothness = 0.4f;

	while (window.isOpen())
	{
		Event event;
		while (window.pollEvent(event))
			if (event.type == Event::Closed)
				window.close();

		Vector2f mousePos = (Vector2f)Mouse::getPosition(window);


		circles[0].setPosition(lerp(circles[0].getPosition(), mousePos, smoothness));

		// Each subsequent circle follows the one before it
		for (int i = 1; i < circleCount; ++i)
		{
			Vector2f target = circles[i - 1].getPosition();
			circles[i].setPosition(lerp(circles[i].getPosition(), target, smoothness));
		}

		window.clear(Color::Black);
		for (CircleShape& c : circles)
			window.draw(c);
		window.display();
	}
}

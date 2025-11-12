#include <SFML/Graphics.hpp>
#include <cmath>
using namespace sf;

constexpr float PI = 3.14159265359f;

void updateArc(ConvexShape& shape, const Vector2f& center, float radius, float startAngle, float endAngle)
{
	if (endAngle < startAngle)
		std::swap(startAngle, endAngle);

	float startRad = startAngle * PI / 180.f;
	float endRad = endAngle * PI / 180.f;

	const int numPoints = 50;
	shape.setPointCount(numPoints + 2); // center + arc points

	shape.setPoint(0, center);

	// Arc points
	for (int i = 0; i <= numPoints; ++i)
	{
		float t = static_cast<float>(i) / numPoints;
		float angle = startRad + t * (endRad - startRad);
		float x = center.x + std::cos(angle) * radius;
		float y = center.y + std::sin(angle) * radius;
		shape.setPoint(i + 1, Vector2f(x, y));
	}
}

int main()
{
	RenderWindow window(VideoMode(800, 600), "Arc Example");

	ConvexShape arc;
	arc.setFillColor(Color::Cyan);

	Vector2f center(400.f, 300.f);
	float radius = 150.f;
	float startAngle = 0.0f;
	float endAngle = 90.0f;


	while (window.isOpen())
	{
		Event event;
		while (window.pollEvent(event))
			if (event.type == Event::Closed)
				window.close();

		updateArc(arc, center, radius, startAngle, endAngle);
		window.clear(Color::Black);
		window.draw(arc);
		window.display();
	}
}

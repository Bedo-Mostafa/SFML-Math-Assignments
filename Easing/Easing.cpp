#include <SFML/Graphics.hpp>
#include <cmath>

const float EASE_FACTOR = 0.1f;
const float MIN_DISTANCE_SQUARED = 25.0f;

sf::CircleShape circle;
sf::Vector2f targetPosition;
bool isMoving = false;


void handleEvents(sf::RenderWindow& window, sf::Event& event) {
	if (event.type == sf::Event::Closed)
		window.close();

	if (event.type == sf::Event::MouseButtonPressed) {
		if (event.mouseButton.button == sf::Mouse::Left) {
			targetPosition = window.mapPixelToCoords({ event.mouseButton.x, event.mouseButton.y });
			isMoving = true;
		}
	}
}

void update(float dt) {
	if (!isMoving)
		return;

	sf::Vector2f currentPos = circle.getPosition();

	sf::Vector2f distanceVector = targetPosition - currentPos;
	float distSq = distanceVector.x * distanceVector.x + distanceVector.y * distanceVector.y;

	if (distSq < MIN_DISTANCE_SQUARED) {
		circle.setPosition(targetPosition);
		isMoving = false;
		return;
	}

	sf::Vector2f movement = distanceVector * EASE_FACTOR * dt * 60.0f;

	circle.move(movement);
}


int main() {
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Non-Linear Movement");
	window.setFramerateLimit(60);

	float radius = 40.0f;
	circle.setRadius(radius);
	circle.setFillColor(sf::Color::Cyan);
	circle.setOrigin(radius, radius);
	circle.setPosition(100.0f, 300.0f);

	sf::Clock clock;

	while (window.isOpen()) {
		sf::Time elapsed = clock.restart();
		float dt = elapsed.asSeconds();

		sf::Event event;
		while (window.pollEvent(event)) {
			handleEvents(window, event);
		}

		update(dt);

		window.clear(sf::Color(20, 20, 20));
		window.draw(circle);
		window.display();
	}

	return 0;
}
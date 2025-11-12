#include <SFML/Graphics.hpp>
#include <cmath>

const float JUMP_DURATION = 1.0f;
const float JUMP_HEIGHT_MULTIPLIER = 100.0f;
const float FLOOR_Y_COORD = 525.0f;

// --- Quadratic Coefficients (f(t) = At^2 + Bt + C) ---
const float A_COEF = -4.0f;
const float B_COEF = 4.0f;
const float C_COEF = 0.0f;

sf::CircleShape ball;
sf::Vector2f initialPosition;
sf::Clock jumpClock;
bool isJumping = false;

void updateJumpPosition(float elapsedTime) {
	if (!isJumping) return;

	float timeRatio = elapsedTime / JUMP_DURATION;

	if (timeRatio >= 1.0f) {
		ball.setPosition(initialPosition.x, initialPosition.y);
		isJumping = false;
		return;
	}

	float heightFactor = (A_COEF * timeRatio * timeRatio) + (B_COEF * timeRatio) + C_COEF;

	float displacementY = heightFactor * JUMP_HEIGHT_MULTIPLIER;

	ball.setPosition(initialPosition.x, initialPosition.y - displacementY);
}


int main() {
	sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Ball Jump with Quadratic");
	window.setFramerateLimit(60);

	float radius = 25.0f;
	ball.setRadius(radius);
	ball.setFillColor(sf::Color(64, 169, 219));
	ball.setOrigin(radius, radius);

	initialPosition = sf::Vector2f(400.0f, FLOOR_Y_COORD - radius);
	ball.setPosition(initialPosition);


	sf::RectangleShape floor(sf::Vector2f(800.0f, 20.0f));
	floor.setFillColor(sf::Color(100, 70, 40));
	floor.setPosition(0.0f, FLOOR_Y_COORD);


	while (window.isOpen()) {
		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				window.close();

			if (event.type == sf::Event::KeyPressed) {
				if (event.key.code == sf::Keyboard::Space && !isJumping) {
					isJumping = true;
					jumpClock.restart();
				}
			}
		}

		if (isJumping) {
			updateJumpPosition(jumpClock.getElapsedTime().asSeconds());
		}


		window.clear(sf::Color(25, 25, 45));

		window.draw(floor);

		window.draw(ball);

		window.display();
	}

	return 0;
}
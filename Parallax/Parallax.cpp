#include <SFML/Graphics.hpp>
using namespace sf;

void setupLayer(Texture& tex, Sprite& sprite, const std::string& path, const Vector2u& windowSize)
{
    tex.loadFromFile(path);
    tex.setRepeated(true);
    sprite.setTexture(tex);
    sprite.setPosition(0, 0);
}

void moveLayer(Sprite& sprite, float speed, float dt)
{
    IntRect rect = sprite.getTextureRect();
    rect.left += static_cast<int>(speed * dt);
    sprite.setTextureRect(rect);
}

int main()
{
    RenderWindow window(VideoMode(592, 272), "Parallax Scrolling - Repeated Textures");
    window.setFramerateLimit(60);

    Texture t1, t2, t3, t4;
    Sprite s1, s2, s3, s4;

    setupLayer(t1, s1, "Images/background_1.png", window.getSize());
    setupLayer(t2, s2, "Images/background_2.png", window.getSize());
    setupLayer(t3, s3, "Images/background_3.png", window.getSize());
    setupLayer(t4, s4, "Images/background_4.png", window.getSize());

    float s1Speed = 30.f;
    float s2Speed = 60.f;
    float s3Speed = 100.f;
    float s4Speed = 160.f;

    Clock clock;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
            if (event.type == Event::Closed)
                window.close();

        float dt = clock.restart().asSeconds();

        moveLayer(s1, s1Speed, dt);
        moveLayer(s2, s2Speed, dt);
        moveLayer(s3, s3Speed, dt);
        moveLayer(s4, s4Speed, dt);

        window.clear();
        window.draw(s1);
        window.draw(s2);
        window.draw(s3);
        window.draw(s4);
        window.display();
    }
}

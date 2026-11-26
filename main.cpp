#include <SFML/Graphics.hpp>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <optional>
#include <string>

namespace
{
constexpr unsigned windowWidth = 900;
constexpr unsigned windowHeight = 600;
constexpr float radius = 42.f;
constexpr float initialSpeed = 220.f;

struct Ball
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    float mass;
    sf::Color color;
};

struct Simulation
{
    Ball first{{260.f, 300.f}, {initialSpeed, 0.f}, 2.f, sf::Color(75, 170, 255)};
    Ball second{{640.f, 300.f}, {-initialSpeed, 0.f}, 2.f, sf::Color(255, 145, 75)};
    bool paused = false;
    bool collided = false;
};

float dot(sf::Vector2f a, sf::Vector2f b)
{
    return a.x * b.x + a.y * b.y;
}

sf::Vector2f operator+(sf::Vector2f a, sf::Vector2f b)
{
    return {a.x + b.x, a.y + b.y};
}

sf::Vector2f operator-(sf::Vector2f a, sf::Vector2f b)
{
    return {a.x - b.x, a.y - b.y};
}

sf::Vector2f operator*(sf::Vector2f v, float scalar)
{
    return {v.x * scalar, v.y * scalar};
}

void reset(Simulation& simulation)
{
    simulation.first.position = {260.f, 300.f};
    simulation.first.velocity = {initialSpeed, 0.f};
    simulation.second.position = {640.f, 300.f};
    simulation.second.velocity = {-initialSpeed, 0.f};
    simulation.collided = false;
    simulation.paused = false;
}

void collide(Ball& a, Ball& b, bool& alreadyCollided)
{
    sf::Vector2f difference = b.position - a.position;
    const float distanceSquared = dot(difference, difference);
    const float minimumDistance = 2.f * radius;
    if (distanceSquared >= minimumDistance * minimumDistance)
    {
        alreadyCollided = false;
        return;
    }

    const float distance = std::sqrt(distanceSquared);
    const sf::Vector2f normal = distance > 0.0001f
        ? difference * (1.f / distance)
        : sf::Vector2f{1.f, 0.f};

    // Separate overlapping circles so the simulation cannot apply the impulse repeatedly.
    const float overlap = minimumDistance - distance;
    const float inverseMassA = 1.f / a.mass;
    const float inverseMassB = 1.f / b.mass;
    const float inverseMassSum = inverseMassA + inverseMassB;
    a.position = a.position - normal * (overlap * inverseMassA / inverseMassSum);
    b.position = b.position + normal * (overlap * inverseMassB / inverseMassSum);

    const float relativeNormalSpeed = dot(b.velocity - a.velocity, normal);
    if (relativeNormalSpeed < 0.f && !alreadyCollided)
    {
        // Coefficient of restitution e=1: a central, perfectly elastic collision.
        const float impulseMagnitude = -2.f * relativeNormalSpeed / inverseMassSum;
        const sf::Vector2f impulse = normal * impulseMagnitude;
        a.velocity = a.velocity - impulse * inverseMassA;
        b.velocity = b.velocity + impulse * inverseMassB;
        alreadyCollided = true;
    }
}

void simulate(Simulation& simulation, float dt)
{
    if (simulation.paused)
        return;

    for (Ball* ball : {&simulation.first, &simulation.second})
    {
        ball->position = ball->position + ball->velocity * dt;

        if (ball->position.x - radius < 0.f)
        {
            ball->position.x = radius;
            ball->velocity.x = std::abs(ball->velocity.x);
        }
        if (ball->position.x + radius > windowWidth)
        {
            ball->position.x = windowWidth - radius;
            ball->velocity.x = -std::abs(ball->velocity.x);
        }
        if (ball->position.y - radius < 110.f)
        {
            ball->position.y = 110.f + radius;
            ball->velocity.y = std::abs(ball->velocity.y);
        }
        if (ball->position.y + radius > windowHeight - 30.f)
        {
            ball->position.y = windowHeight - 30.f - radius;
            ball->velocity.y = -std::abs(ball->velocity.y);
        }
    }
    collide(simulation.first, simulation.second, simulation.collided);
}

void drawBall(sf::RenderWindow& window, const Ball& ball, const sf::Font& font, const std::string& label)
{
    sf::CircleShape shape(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition(ball.position);
    shape.setFillColor(ball.color);
    shape.setOutlineThickness(3.f);
    shape.setOutlineColor(sf::Color(235, 240, 250));
    window.draw(shape);

    sf::Text massText(font, label + "\n" + std::to_string(static_cast<int>(ball.mass)) + " kg", 17);
    massText.setFillColor(sf::Color::White);
    massText.setPosition({ball.position.x - 30.f, ball.position.y - 23.f});
    window.draw(massText);
}

void render(sf::RenderWindow& window, const Simulation& simulation, const sf::Font& font)
{
    window.clear(sf::Color(22, 26, 36));

    sf::RectangleShape floor({static_cast<float>(windowWidth), 3.f});
    floor.setPosition({0.f, static_cast<float>(windowHeight - 30)});
    floor.setFillColor(sf::Color(80, 92, 112));
    window.draw(floor);

    drawBall(window, simulation.first, font, "A");
    drawBall(window, simulation.second, font, "B");

    const std::string status = simulation.paused ? "Pause" : (simulation.collided ? "Collision" : "Motion");
    sf::Text info(font,
        "Collision central\n"
        "A: mass " + std::to_string(static_cast<int>(simulation.first.mass)) + " kg, v= (" +
        std::to_string(static_cast<int>(simulation.first.velocity.x)) + ", " +
        std::to_string(static_cast<int>(simulation.first.velocity.y)) + ") px/s\n"
        "B: mass " + std::to_string(static_cast<int>(simulation.second.mass)) + " kg, v= (" +
        std::to_string(static_cast<int>(simulation.second.velocity.x)) + ", " +
        std::to_string(static_cast<int>(simulation.second.velocity.y)) + ") px/s\n"
        "Left/Right: select ball | Up/Down: mass | WASD: modify initial velocity\n"
        "Space: pause | R: restart | " + status, 17);
    info.setPosition({20.f, 16.f});
    info.setFillColor(sf::Color(225, 230, 240));
    window.draw(info);
    window.display();
}
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({windowWidth, windowHeight}), "Collision");
    window.setFramerateLimit(120);

    sf::Font font;
    if (!font.openFromFile("resources/fonts/arial.ttf") &&
        !font.openFromFile("../resources/fonts/arial.ttf") &&
        !font.openFromFile("../../../resources/fonts/arial.ttf"))
        return 1;

    Simulation simulation;
    Ball* selected = &simulation.first;
    sf::Clock clock;
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                    window.close();
                if (key->code == sf::Keyboard::Key::Left)
                    selected = &simulation.first;
                if (key->code == sf::Keyboard::Key::Right)
                    selected = &simulation.second;
                if (key->code == sf::Keyboard::Key::Space)
                    simulation.paused = !simulation.paused;
                if (key->code == sf::Keyboard::Key::R)
                    reset(simulation);

                if (key->code == sf::Keyboard::Key::Up)
                    selected->mass += 1.f;
                if (key->code == sf::Keyboard::Key::Down)
                    selected->mass = std::max(1.f, selected->mass - 1.f);

                constexpr float speedStep = 30.f;
                if (key->code == sf::Keyboard::Key::A) selected->velocity.x -= speedStep;
                if (key->code == sf::Keyboard::Key::D) selected->velocity.x += speedStep;
                if (key->code == sf::Keyboard::Key::W) selected->velocity.y -= speedStep;
                if (key->code == sf::Keyboard::Key::S) selected->velocity.y += speedStep;
            }
        }

        simulate(simulation, std::min(clock.restart().asSeconds(), 0.02f));
        render(window, simulation, font);
    }
}




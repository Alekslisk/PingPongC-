#include "Core/Paddel.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <iostream>

Paddel:: Paddel(float startX, float startY)
    : GameObject(startX, startY), m_speed(10.0f), m_height(20.0f), m_width(10.0f)
{

}

void Paddel::update()
{
    if (m_x < 400.0f) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) m_y -= m_speed;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) m_y += m_speed;
    } else {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) m_y -= m_speed;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) m_y += m_speed;
    }

    if (m_y < 0.0f) m_y = 0.0f;
    if (m_y > 500.0f) m_y = 500.0f;
}

void Paddel::moveUp()
{
    m_y -= m_speed;
    if(m_y < 0) m_y = 0;
}

void Paddel::moveDown()
{
    m_y += m_speed;
    if(m_y > 600 - m_height) m_y = 600 - m_height;
}

void Paddel::setY(float newY)
{
    m_y = newY;
}

void Paddel::draw(sf::RenderWindow& window) const {
    sf::RectangleShape shape(sf::Vector2f(m_width, m_height));
    shape.setPosition(m_x, m_y);
    shape.setFillColor(sf::Color::White);
    window.draw(shape);
}

sf::FloatRect Paddel::getBounds() const {
    return sf::FloatRect(m_x, m_y, m_width, m_height);
}
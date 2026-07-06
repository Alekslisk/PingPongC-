#include "Core/Ball.hpp"
#include <SFML/Graphics.hpp>

#include <iostream>

Ball::Ball(float startX, float startY) 
: GameObject(startX, startY), m_velocityX(5.0f), m_velocityY(5.0f), m_radius(5.0f)
{

}

void Ball::update()
{
    m_x += m_velocityX;
    m_y += m_velocityY;

    if (m_y <= 0 || m_y >= 600 - m_radius * 2) bounceVertical();
    if (m_x <= 0 || m_x >= 800 - m_radius * 2) bounceHorizontal();
}

void Ball::bounceHorizontal()
{
    m_velocityX = -m_velocityX;
}

void Ball::bounceVertical()
{
    m_velocityY = -m_velocityY;
}

void Ball::setPosition(float newX, float newY)
{
    m_x = newX;
    m_y = newY;
}

void Ball::draw(sf::RenderWindow& window) const {
    sf::CircleShape shape(m_radius);
    shape.setPosition(m_x, m_y);
    shape.setFillColor(sf::Color::White); 
    window.draw(shape);
}

sf::FloatRect Ball::getBounds() const {
    return sf::FloatRect(m_x, m_y, m_radius * 2.0f, m_radius * 2.0f);
}

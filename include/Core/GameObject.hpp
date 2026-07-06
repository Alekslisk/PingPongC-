#ifndef GAMEOBJECT_HPP
#define GAMEOBJECT_HPP
#include <SFML/Graphics/Rect.hpp>


namespace sf { class RenderWindow; }

class GameObject{
    protected:
        float m_y;
        float m_x;

    public:
        GameObject(float startX, float startY);

        virtual ~GameObject() = default;

        virtual void update() = 0;
        virtual void draw(sf::RenderWindow& window) const = 0;
        virtual sf::FloatRect getBounds() const = 0;

        float getX() const {return m_x;}
        float getY() const {return m_y;}
};


#endif
#ifndef PADDEL_HPP
#define PADDEL_HPP

#include "GameObject.hpp"

namespace sf { class RenderWindow; }

class Paddel : public GameObject{
    private:
        float m_speed;
        float m_height;
        float m_width;
    
    public:
        Paddel(float startX, float startY);

        void update() override;
        void draw(sf::RenderWindow& window) const override;
        sf::FloatRect getBounds() const override;

        void moveUp();
        void moveDown();

        void setY(float newY);

};

#endif
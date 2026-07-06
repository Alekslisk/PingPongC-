#ifndef BALL_HPP
#define BALLL_HPP

namespace sf { class RenderWindow; }
#include "GameObject.hpp"

class Ball : public GameObject{
    private:
        float m_velocityX;
        float m_velocityY;
        float m_radius;
    
    public:
        Ball(float startX, float startY);

        void update() override;
        void draw(sf::RenderWindow& window) const override;
        sf::FloatRect getBounds() const override;


        void bounceHorizontal();
        void bounceVertical();

        void setPosition(float newX, float newY);
};

#endif
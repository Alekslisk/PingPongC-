#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include <memory>

#include <SFML/Graphics.hpp>

class GameObject;

class Game {
    private:
        bool m_isRunning;

        sf::RenderWindow m_window;

        std::vector<std::unique_ptr<GameObject>> m_gameObjects;

    public:
        Game();
        ~Game();

        void run();
    
    private:
        void processInput();
        void update();
        void render();
};

#endif
#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include <memory>

#include "Core/Ball.hpp"
#include "Core/Paddel.hpp"
#include "Network/NetworkManager.hpp"

#include <SFML/Graphics.hpp>

class GameObject;

class Game {
    private:

        sf::RenderWindow m_window;

        std::unique_ptr<Ball> m_ball;
        std::unique_ptr<Paddel> m_paddle1; // Левая (Хост)
        std::unique_ptr<Paddel> m_paddle2; // Правая (Клиент)

        NetworkManager m_network; // Наш менеджер сети
        NetworkRole m_role;

    public:
        Game(NetworkRole role, const std::string& ip, const std::string& password);
        ~Game();

        void run();
    
    private:
        void processInput();
        void update();
        void render();
};

#endif
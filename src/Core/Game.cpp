#include "Core/Game.hpp"
#include <iostream>
#include <thread>
#include <chrono>

#include <SFML/Graphics.hpp>

Game::Game(NetworkRole role, const std::string& ip, const std::string& password) 
    : m_window(sf::VideoMode(800, 600), "Ping-Pong"), m_role(role)
{
    std::cout << "[GAME] Game started\n";

    m_window.setFramerateLimit(60); // 60 FPS

    m_ball = std::make_unique<Ball>(400.0f, 300.0f);
    m_paddle1 = std::make_unique<Paddel>(20.0f, 250.0f);
    m_paddle2 = std::make_unique<Paddel>(760.0f, 250.0f);

    if (m_role == NetworkRole::Host) {
        // Хост открывает порт и устанавливает пароль-пропуск
        if (!m_network.hostGame(53000, password)) {
            std::cerr << "Network Error: Could not host game or wrong password.\n";
        }
    } else if (m_role == NetworkRole::Client) {
        // Клиент стучится по IP и называет пароль
        if (!m_network.connectToHost(ip, 53000, password)) {
            std::cerr << "Network Error: Could not connect to host. Wrong IP or password.\n";
        }
    }

}

Game::~Game() 
{
    std::cout << "[GAME] Game ended\n";
}

void Game::run(){
    while(m_window.isOpen()){
        processInput();
        update();
        render();

        std::this_thread::sleep_for(std::chrono::milliseconds(33));
    }
}

void Game::processInput(){
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window.close(); 
        }
    }
}

void Game::update() {
    // РЕЖИМ 1: Локальная игра (без сети)
    if (m_role == NetworkRole::None) {
        m_paddle1->update(); // Управляется W/S
        m_paddle2->update(); // Управляется Стрелками
        m_ball->update();
        
        // Локальная проверка коллизий AABB
        if (m_ball->getBounds().intersects(m_paddle1->getBounds()) || 
            m_ball->getBounds().intersects(m_paddle2->getBounds())) {
            m_ball->bounceHorizontal();
        }
    } 
    // РЕЖИМ 2: СЕРВЕР (Авторитет)
    else if (m_role == NetworkRole::Host) {
        m_paddle1->update(); // Хост двигает левую ракетку W/S
        m_ball->update();    // Хост двигает мяч

        // Хост считает коллизии за всех
        if (m_ball->getBounds().intersects(m_paddle1->getBounds()) || 
            m_ball->getBounds().intersects(m_paddle2->getBounds())) {
            m_ball->bounceHorizontal();
        }

        // 1. Принимаем позицию ракетки от Клиента
        sf::Packet receivePacket;
        if (m_network.receivePacket(receivePacket)) {
            float clientPaddleY;
            receivePacket >> clientPaddleY;
            m_paddle2->setY(clientPaddleY);
        }

        // 2. Отправляем Клиенту эталонные данные (Мяч + Левая ракетка)
        sf::Packet sendPacket;
        sendPacket << m_ball->getX() << m_ball->getY() << m_paddle1->getY();
        m_network.sendPacket(sendPacket);
    } 
    // РЕЖИМ 3: КЛИЕНТ (Только отображение и отправка нажатий)
    else if (m_role == NetworkRole::Client) {
        m_paddle2->update(); // Клиент двигает правую ракетку Стрелками

        // 1. Отправляем Хосту свою координату Y
        sf::Packet sendPacket;
        sendPacket << m_paddle2->getY();
        m_network.sendPacket(sendPacket);

        // 2. Принимаем истинное положение мяча и левой ракетки от Хоста
        sf::Packet receivePacket;
        if (m_network.receivePacket(receivePacket)) {
            float ballX, ballY, hostPaddleY;
            receivePacket >> ballX >> ballY >> hostPaddleY;
            
            // Жестко перезаписываем координаты (подчиняемся Хосту)
            m_ball->setPosition(ballX, ballY); // Убедись, что в Ball есть метод setPosition()
            m_paddle1->setY(hostPaddleY);
        }
    }
}

void Game::render() {
    m_window.clear(sf::Color::Black);
    m_ball->draw(m_window);
    m_paddle1->draw(m_window);
    m_paddle2->draw(m_window);
    m_window.display();
}
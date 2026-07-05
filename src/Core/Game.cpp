#include "Core/Game.hpp"
#include "Core/Ball.hpp"
#include "Core/Paddel.hpp"
#include "Core/GameObject.hpp"
#include <iostream>
#include <thread>
#include <chrono>

#include <SFML/Graphics.hpp>

Game::Game() : m_isRunning(true)
{
    std::cout << "Игровой движок пинга понго инициализирован...";

    m_window.create(sf::VideoMode(800, 600), "P2P Pong");
    m_window.setFramerateLimit(60); // 60 FPS

    // Добавляем мяч по центру и две ракетки по краям
    m_gameObjects.push_back(std::make_unique<Ball>(400.0f, 300.0f));
    m_gameObjects.push_back(std::make_unique<Paddel>(20.0f, 250.0f));
    m_gameObjects.push_back(std::make_unique<Paddel>(760.0f, 250.0f));
}

Game::~Game() 
{
    std::cout << "Наигрался...";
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

void Game::update(){
    for(auto& obj : m_gameObjects){
        obj->update();
    }
}

void Game::render(){
    m_window.clear(sf::Color::Black); // Заливаем фон черным

    for (const auto& obj : m_gameObjects) {
        obj->draw(m_window);
    }

    m_window.display();
}
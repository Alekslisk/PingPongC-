#include "Core/Game.hpp"
#include <iostream>
#include <string>

int main() {
    std::cout << "--- PING PONG ---" << std::endl;
    std::cout << "1. Local Game (Hot-seat)" << std::endl;
    std::cout << "2. Host Multiplayer Game" << std::endl;
    std::cout << "3. Join Multiplayer Game" << std::endl;
    std::cout << "Select mode (1-3): ";
    
    int choice;
    std::cin >> choice;

    NetworkRole role = NetworkRole::None;
    std::string ip = "127.0.0.1"; 
    std::string password = "default_pass"; // Пароль по умолчанию

    if (choice == 2) {
        role = NetworkRole::Host;
        std::cout << "Create a password for your server: ";
        std::cin >> password; // Хост задает пароль
    } 
    else if (choice == 3) {
        role = NetworkRole::Client;
        std::cout << "Enter Host IP (e.g. 127.0.0.1): ";
        std::cin >> ip;
        std::cout << "Enter Server Password: ";
        std::cin >> password; // Клиент вводит пароль
    }

    // Передаем и IP, и ПАРОЛЬ в нашу игру
    Game game(role, ip, password);
    game.run();

    return 0;
}
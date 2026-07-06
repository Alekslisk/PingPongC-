#pragma once
#include <SFML/Network.hpp>
#include <string>

enum class NetworkRole { None, Host, Client };

class NetworkManager {
private:
    sf::TcpSocket m_socket;
    sf::TcpListener m_listener;
    NetworkRole m_role = NetworkRole::None;

public:
    NetworkManager();
    
    // Инициализация
    bool hostGame(unsigned short port, const std::string& password);
    bool connectToHost(const std::string& ip, unsigned short port, const std::string& password);
    void disconnect();
    
    // Передача данных
    void sendPacket(sf::Packet& packet);
    bool receivePacket(sf::Packet& packet);

    NetworkRole getRole() const;
};
#include "Network/NetworkManager.hpp"
#include <iostream>

NetworkManager::NetworkManager() : m_role(NetworkRole::None) {}

bool NetworkManager::hostGame(unsigned short port, const std::string& password) {
    std::cout << "Waiting for client on port " << port << "...\n";
    
    if (m_listener.listen(port) != sf::Socket::Done) return false;
    
    // 1. Пускаем первого встречного в коридор
    if (m_listener.accept(m_socket) != sf::Socket::Done) return false;
    
    // 2. Ждем от него пароль (сокет пока блокирующий, так что ждем)
    sf::Packet authPacket;
    if (m_socket.receive(authPacket) == sf::Socket::Done) {
        std::string receivedPassword;
        authPacket >> receivedPassword;
        
        // 3. Проверяем пароль
        if (receivedPassword == password) {
            std::cout << "Client authenticated successfully!\n";
            m_socket.setBlocking(false); // Теперь можно играть
            m_role = NetworkRole::Host;
            return true;
        } else {
            std::cout << "Wrong password! Kicking client.\n";
        }
    }
    
    // Если пароль не подошел или произошла ошибка
    m_socket.disconnect();
    return false;
}

bool NetworkManager::connectToHost(const std::string& ip, unsigned short port, const std::string& password) {
    std::cout << "Connecting to " << ip << ":" << port << "...\n";
    
    if (m_socket.connect(ip, port, sf::seconds(5.f)) != sf::Socket::Done) {
        return false;
    }
    
    // 1. Сразу после подключения отправляем пароль
    sf::Packet authPacket;
    authPacket << password;
    m_socket.send(authPacket);
    
    std::cout << "Connected! Password sent.\n";
    m_socket.setBlocking(false);
    m_role = NetworkRole::Client;
    return true;
}

void NetworkManager::sendPacket(sf::Packet& packet) {
    if (m_role != NetworkRole::None) {
        m_socket.send(packet);
    }
}

bool NetworkManager::receivePacket(sf::Packet& packet) {
    if (m_role != NetworkRole::None) {
        return m_socket.receive(packet) == sf::Socket::Done;
    }
    return false;
}

void NetworkManager::disconnect() {
    // Закрываем сокет передачи данных
    m_socket.disconnect(); 
    
    // Если мы Хост, закрываем еще и "прослушку" порта, 
    // чтобы ОС освободила порт 53000
    m_listener.close();    
    
    // Сбрасываем роль
    m_role = NetworkRole::None; 
    std::cout << "Disconnected from network.\n";
}

NetworkRole NetworkManager::getRole() const {
    return m_role;
}
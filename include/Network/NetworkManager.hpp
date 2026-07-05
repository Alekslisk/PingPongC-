#ifndef NETWORKMANAGER_HPP
#define NETWORKMANAGER_HPP

#include <string>

enum class NetworkRole {Host, Client};

class NetworkManager{
    private:
        NetworkRole m_role;

    public:
        NetworkManager(NetworkRole role);

        bool connectToPeer(const std::string& ip, unsigned short port);

        void sendData(float myPaddelY, float ballX, float ballY);

        void receiveData(float& enemyPaddel, float& ballX, float& ballY);

        NetworkRole getRole() const {return m_role;};
};


#endif
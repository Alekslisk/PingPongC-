cmake_minimum_required(VERSION 3.14)
project(P2PPong VERSION 1.0)

find_package(SFML 2.6 COMPONENTS graphics window system network REQUIRED)

include_directories(include)

add_executable(PongGame 
    src/main.cpp 
    src/Core/Game.cpp 
    src/Core/GameObject.cpp
    src/Core/Ball.cpp 
    src/Core/Paddle.cpp
)

target_link_libraries(PongGame PRIVATE 
    sfml-graphics 
    sfml-window 
    sfml-system 
    sfml-network
)
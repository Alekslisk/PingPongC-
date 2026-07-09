cmake_minimum_required(VERSION 3.14)
project(P2PPong VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)

# 1. Говорим CMake, что будем качать зависимости сами
include(FetchContent)

message(STATUS "Скачивание SFML версии 2.6.2 напрямую с GitHub...")

# 2. Указываем ссылку на официальный гитхаб и ЖЕСТКО фиксируем нужную тебе ветку 2.6.x
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        2.6.2 
)
FetchContent_MakeAvailable(SFML)

# 3. Собираем твою игру
add_executable(PongGame 
    src/main.cpp 
    src/Core/Game.cpp 
    src/Core/GameObject.cpp
    src/Core/Ball.cpp 
    src/Core/Paddel.cpp
    src/Network/NetworkManager.cpp
)

target_include_directories(PongGame PRIVATE include)

# 4. Линкуем. Обрати внимание: при сборке с GitHub мы оставляем старые имена!
target_link_libraries(PongGame PRIVATE 
    sfml-graphics 
    sfml-window 
    sfml-system 
    sfml-network
)
cmake_minimum_required(VERSION 4.0)
project(lab_game)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# --- Подключение SFML через FetchContent ---
include(FetchContent)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        3.0.1          # Фиксируем версию для воспроизводимости
        GIT_SHALLOW    ON             # Не качать всю историю git (быстрее)
        EXCLUDE_FROM_ALL SYSTEM       # Не устанавливать SFML глобально
)

FetchContent_MakeAvailable(SFML)

add_executable(lab_game src/main.cpp
        src/model/interfaces/IUpdatable.h
        src/model/interfaces/IDamageable.h
        src/model/entities/Entity.h
        src/model/entities/Entity.cpp
        src/model/entities/Character.h
        src/model/entities/Character.cpp
        src/model/entities/Player.h
        src/model/entities/Player.cpp
        src/model/entities/Mob.h
        src/model/entities/Mob.cpp
        src/model/entities/Base.h
        src/model/entities/Base.cpp
        src/model/Game.h
        src/model/Game.cpp
        src/view/View.h
        src/view/View.cpp
        src/controller/Controller.h
        src/controller/Controller.cpp
        src/model/entities/Projectile.h
        src/model/entities/Projectile.cpp
        src/model/entities/HealthEntity.h
        src/model/entities/HealthEntity.cpp
        src/model/entities/Turret.h
        src/model/entities/Turret.cpp
        src/model/entities/FastMob.h
        src/model/entities/TankMob.h
        src/model/entities/WaveManager.h
        src/model/entities/WaveManager.cpp)

target_compile_features(lab_game PRIVATE cxx_std_17)

# Линкуем SFML. Имена таргетов SFML 3 имеют префикс SFML::
target_link_libraries(lab_game PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::System
)

target_compile_definitions(lab_game PRIVATE
        ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets"
)

#pragma once
#include <vector>
#include <cstdint>
#include <variant>
#include <glm/vec2.hpp>
#include <own/enemy.h>
void clearAllEntities();
struct ECL {
    EnemyData enemy = {};       // Índice de enemy_registry
    uint16_t amount = 1;      // Cantidad de enemigos
    uint32_t delay = 0;       // Espera antes de ejecutar
    uint16_t shooter = 0;
    uint32_t time=0;

    bool spawnMode = false;
    std::vector<glm::vec2> spawn;
    std::vector<MovePath> paths;
};

#include <vector>
extern std::vector<ECL> ecl_commands;
void ECLLoad();
void ECLLoop();
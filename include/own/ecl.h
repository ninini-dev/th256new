#pragma once
#include <vector>
#include <cstdint>
#include <glm/vec2.hpp>
#include <own/enemy.h>

struct ECL {
    uint16_t enemy = 0;       // Índice de enemy_registry
    uint16_t amount = 1;      // Cantidad de enemigos
    uint32_t delay = 0;       // Espera antes de ejecutar
    uint16_t shooter = 0;

    bool spawnMode = false;
    std::vector<glm::vec2> spawn;
};
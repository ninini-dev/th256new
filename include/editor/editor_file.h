#pragma once
#include <ecl.h>

#include <fstream>
#include <cstdint>
#include <limits>
#include <algorithm>

// Escritura de valores individuales
template<typename T>
bool writeValue(std::ofstream& f, const T& value) {
    return static_cast<bool>(
        f.write(reinterpret_cast<const char*>(&value), sizeof(T))
    );
}

// Lectura de valores individuales
template<typename T>
bool readValue(std::ifstream& f, T& value) {
    return static_cast<bool>(
        f.read(reinterpret_cast<char*>(&value), sizeof(T))
    );
}

bool saveECL(const std::string& path) {
    std::ofstream f(path, std::ios::binary);

    if (!f) return false;

    // Magic + version
    const char magic[4] = {'E', 'C', 'L', '1'};
    f.write(magic, 4);

    uint32_t version = 1;
    uint32_t count = static_cast<uint32_t>(ecl_commands.size());

    if (ecl_commands.size() > UINT32_MAX) return false;

    writeValue(f, version);
    writeValue(f, count);

    for (const ECL& e : ecl_commands) {

        // EnemyData
        writeValue(f, static_cast<uint64_t>(e.enemy.hp));
        writeValue(f, static_cast<uint64_t>(e.enemy.sprite));
        writeValue(f, static_cast<uint64_t>(e.enemy.drop));

        // Command
        writeValue(f, e.amount);
        writeValue(f, e.delay);
        writeValue(f, e.shooter);
        writeValue(f, e.time);

        uint8_t spawnMode = e.spawnMode ? 1 : 0;
        writeValue(f, spawnMode);

        // Spawn vector
        uint32_t spawnCount = static_cast<uint32_t>(e.spawn.size());
        if (e.spawn.size() > UINT32_MAX) return false;

        writeValue(f, spawnCount);

        for (const glm::vec2& p : e.spawn) {
            writeValue(f, p.x);
            writeValue(f, p.y);
        }
        // Paths vector// Paths vector
        uint32_t pathCount = static_cast<uint32_t>(e.paths.size());

        if (e.paths.size() > UINT32_MAX)
            return false;

        writeValue(f, pathCount);

        for (const MovePath& move : e.paths) {

            if (const BezPath* path = std::get_if<BezPath>(&move)) {

                uint8_t type = 0;
                writeValue(f, type);

                for (int i = 0; i < 3; i++) {
                    writeValue(f, path->x[i]);
                    writeValue(f, path->y[i]);
                }

                writeValue(f, path->t);
            }
            else if (const CircPath* path = std::get_if<CircPath>(&move)) {

                uint8_t type = 1;
                writeValue(f, type);

                writeValue(f, path->r);
                writeValue(f, path->g);
                writeValue(f, path->v);
                writeValue(f, path->c_x);
                writeValue(f, path->c_y);
                writeValue(f, path->off_p_ins);
            }
        }
    }

    return static_cast<bool>(f);
}

bool loadECL(const std::string& path) {
    std::ifstream f(path, std::ios::binary);

    if (!f) return false;

    char magic[4];
    if (!f.read(magic, 4)) return false;

    if (std::string(magic, 4) != "ECL1")
        return false;

    uint32_t version, count;

    if (!readValue(f, version) || version != 1)
        return false;

    if (!readValue(f, count) || count > 100000)
        return false;

    std::vector<ECL> temp;
    temp.reserve(count);

    for (uint32_t i = 0; i < count; i++) {
        ECL e;

        uint64_t hp, sprite, drop;

        if (!readValue(f, hp) ||
            !readValue(f, sprite) ||
            !readValue(f, drop))
            return false;

        if (hp > SIZE_MAX || sprite > SIZE_MAX || drop > SIZE_MAX)
            return false;

        e.enemy.hp = static_cast<size_t>(hp);
        e.enemy.sprite = static_cast<size_t>(sprite);
        e.enemy.drop = static_cast<size_t>(drop);

        if (!readValue(f, e.amount) ||
            !readValue(f, e.delay) ||
            !readValue(f, e.shooter) ||
            !readValue(f, e.time))
            return false;

        uint8_t spawnMode;

        if (!readValue(f, spawnMode) || spawnMode > 1)
            return false;

        e.spawnMode = spawnMode != 0;

        uint32_t spawnCount;

        if (!readValue(f, spawnCount) || spawnCount > 100000)
            return false;

        e.spawn.resize(spawnCount);

        for (auto& p : e.spawn) {
            if (!readValue(f, p.x) ||
                !readValue(f, p.y))
                return false;
        }

        // Paths vector
        uint32_t pathCount;

        if (!readValue(f, pathCount) || pathCount > 100000)
            return false;

        e.paths.clear();
        e.paths.reserve(pathCount);

        for (uint32_t j = 0; j < pathCount; j++) {

            uint8_t type;

            if (!readValue(f, type))
                return false;

            if (type == 0) {

                BezPath path{};

                for (int i = 0; i < 3; i++) {
                    if (!readValue(f, path.x[i]) ||
                        !readValue(f, path.y[i]))
                        return false;
                }

                if (!readValue(f, path.t))
                    return false;

                e.paths.emplace_back(path);
            }
            else if (type == 1) {

                CircPath path{};

                if (!readValue(f, path.r) ||
                    !readValue(f, path.g) ||
                    !readValue(f, path.v) ||
                    !readValue(f, path.c_x) ||
                    !readValue(f, path.c_y) ||
                    !readValue(f, path.off_p_ins))
                    return false;

                e.paths.emplace_back(path);
            }
            else {
                return false;
            }
        }
        temp.push_back(std::move(e));
    }

    ecl_commands.swap(temp);
    ECLLoad();
    return true;
}


#pragma once

#include <own/shooter.h>

#include <fstream>
#include <cstdint>
#include <string>

namespace ShooterFile {

    constexpr uint32_t VERSION = 1;
    constexpr uint32_t SHOOTER_COUNT = 256;
    constexpr uint32_t DIFFICULTY_COUNT = 4;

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

    //================ BULLET =================

    bool saveBullet(std::ofstream& f, const BulletData& b) {
        uint8_t laser = b.isLaser ? 1 : 0;

        return writeValue(f, b.speed) &&
               writeValue(f, b.color) &&
               writeValue(f, b.type) &&
               writeValue(f, laser);
    }

    bool loadBullet(std::ifstream& f, BulletData& b) {
        uint8_t laser;

        if (!readValue(f, b.speed) ||
            !readValue(f, b.color) ||
            !readValue(f, b.type) ||
            !readValue(f, laser))
            return false;

        if (laser > 1 || b.color > WHITE)
            return false;

        b.isLaser = laser != 0;

        return true;
    }

    //================ SHOOTER =================

    bool saveShooter(std::ofstream& f, const ShooterData& sh) {
        return saveBullet(f, sh.bullet) &&
               writeValue(f, sh.rate) &&
               writeValue(f, sh.delay) &&
               writeValue(f, sh.amount) &&
               writeValue(f, sh.spreadBullet) &&
               writeValue(f, sh.bursts) &&
               writeValue(f, sh.spreadBurst);
    }

    bool loadShooter(std::ifstream& f, ShooterData& sh) {
        return loadBullet(f, sh.bullet) &&
               readValue(f, sh.rate) &&
               readValue(f, sh.delay) &&
               readValue(f, sh.amount) &&
               readValue(f, sh.spreadBullet) &&
               readValue(f, sh.bursts) &&
               readValue(f, sh.spreadBurst);
    }
}

//==================================================
// SAVE SHOOTERS
//==================================================

bool saveShooters(const std::string& path) {
    std::ofstream f(path, std::ios::binary);

    if (!f)
        return false;

    // Magic
    const char magic[4] = {'S', 'H', 'R', '1'};

    if (!f.write(magic, 4))
        return false;

    // Header
    if (!ShooterFile::writeValue(f, ShooterFile::VERSION) ||
        !ShooterFile::writeValue(f, ShooterFile::SHOOTER_COUNT) ||
        !ShooterFile::writeValue(f, ShooterFile::DIFFICULTY_COUNT))
        return false;

    // All shooters and difficulties
    for (uint32_t i = 0; i < ShooterFile::SHOOTER_COUNT; i++) {
        for (uint32_t d = 0; d < ShooterFile::DIFFICULTY_COUNT; d++) {

            if (!ShooterFile::saveShooter(f, sh_registry[i][d]))
                return false;
        }
    }

    return static_cast<bool>(f);
}

//==================================================
// LOAD SHOOTERS
//==================================================

bool loadShooters(const std::string& path) {
    std::ifstream f(path, std::ios::binary);

    if (!f)
        return false;

    // Magic
    char magic[4];

    if (!f.read(magic, 4))
        return false;

    if (std::string(magic, 4) != "SHR1")
        return false;

    // Header
    uint32_t version;
    uint32_t shooterCount;
    uint32_t difficultyCount;

    if (!ShooterFile::readValue(f, version) ||
        !ShooterFile::readValue(f, shooterCount) ||
        !ShooterFile::readValue(f, difficultyCount))
        return false;

    if (version != ShooterFile::VERSION ||
        shooterCount != ShooterFile::SHOOTER_COUNT ||
        difficultyCount != ShooterFile::DIFFICULTY_COUNT)
        return false;

    // Temporary registry:
    // The original registry is not modified if loading fails.
    ShooterData temp[256][4]{};

    for (uint32_t i = 0; i < ShooterFile::SHOOTER_COUNT; i++) {
        for (uint32_t d = 0; d < ShooterFile::DIFFICULTY_COUNT; d++) {

            if (!ShooterFile::loadShooter(f, temp[i][d]))
                return false;
        }
    }

    // Apply loaded data
    for (uint32_t i = 0; i < ShooterFile::SHOOTER_COUNT; i++) {
        for (uint32_t d = 0; d < ShooterFile::DIFFICULTY_COUNT; d++) {
            sh_registry[i][d] = temp[i][d];
        }
    }

    return true;
}

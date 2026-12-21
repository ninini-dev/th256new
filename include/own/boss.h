#pragma once
void bossLoop();
void hpBarLoop();
namespace Boss {
    float* getX();
    float* getY();
    int getCount();
    int* getHP();
    void killBoss();
}
struct SpellCard {
    size_t hp,drop;
};
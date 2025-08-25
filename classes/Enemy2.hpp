#ifndef ENEMY2_HPP
#define ENEMY2_HPP
#include "Enemies.hpp"

class Enemy2 : public Enemies {
public:
    Enemy2(float x, float y); //constructor

    bool Damage(float damage, GunType guntype) override; 
    std::vector<std::unique_ptr<Projectile>> Shoot(const player& player, float currentTime) override;
};

#endif
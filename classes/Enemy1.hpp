#ifndef ENEMY1_HPP
#define ENEMY1_HPP
#include "Enemies.hpp"

class Enemy1 : public Enemies {
public:
    Enemy1(float x, float y);//constructor

    bool Damage(float damage, GunType guntype) override; 
    std::vector<std::unique_ptr<Projectile>> Shoot(const player& player, float currentTime) override;
};

#endif
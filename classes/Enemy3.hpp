#ifndef Enemy3_HPP
#define Enemy3_HPP
#include "Enemies.hpp"

class Enemy3 : public Enemies {
public:
    Enemy3(float x, float y); //constructorE

    bool Damage(float damage, GunType guntype) override; 
    std::vector<std::unique_ptr<Projectile>> Shoot(const player& player, float currentTime) override;
};

#endif
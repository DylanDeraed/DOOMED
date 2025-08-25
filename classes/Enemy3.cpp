#include "Projectile.hpp"
#include "Enemy3.hpp"
#include "Projectile.hpp"
#include <cmath>

Enemy3::Enemy3(float x, float y) : Enemies(x, y, ENEMY_TYPE3) {
    health = 10.0f; 
} //constructor

/*In my game, there are three enemy types and three gun types. Each enemy type can be killed by only the correct gun type
        Enemy type 1 is killed by gun type 1
        Enemy type 2 is killed by gun type 2
        Enemy type 3 is killed by gun type 3*/
bool Enemy3::Damage(float damage, GunType guntype) {
    if (guntype == GUN3) {
        health -= damage;
        if (health <= 0) {
            alive = false;
            return true;
        }
    }
    return false;
}

/*Each enemy types will shoots projectiles in different ways :
        Enemy type 1 will shoot one projectile towards the enemies with a cooldown
        Enemy type 2 will shoot three projectiles towards the player with a cooldown
        Enemy type 3 will shot ten projectiles in circles with a cooldown
ChatGPT advised me to use std::unique_ptr<Projectile> instead of simple vectors. It is better for memory leaks, polymorphism when you have different type of projectiles
It stores pointers to the object and not the object. It also helps me for the overall structure and desing of this function*/
std::vector<std::unique_ptr<Projectile>> Enemy3::Shoot(const player& player, float currentTime) {
    std::vector<std::unique_ptr<Projectile>> projectiles;
    if (!alive || shootCooldown > 0 || !canShoot(player, currentTime)) {
        return projectiles;
    }
    shootCooldown = maxShootCooldown;
    int numProjectiles = 10;
    float angleStep = 2.0f * M_PI / numProjectiles;
    for (int i = 0; i < numProjectiles; ++i) {
        float angle = i * angleStep;
        float tx = x + std::cos(angle);
        float ty = y + std::sin(angle);
        projectiles.push_back(std::make_unique<Projectile>(x, y, tx, ty, 9.0f, 1.5f));
    }
    
    return projectiles;
}
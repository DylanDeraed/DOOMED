#include "Projectile.hpp"
#include "Enemy2.hpp"
#include "Projectile.hpp"
#include <cmath>

Enemy2::Enemy2(float x, float y) : Enemies(x, y, ENEMY_TYPE2) {
    health = 10.0f;
} //constructor

/*In my game, there are three enemy types and three gun types. Each enemy type can be killed by only the correct gun type
        Enemy type 1 is killed by gun type 1
        Enemy type 2 is killed by gun type 2
        Enemy type 3 is killed by gun type 3*/
bool Enemy2::Damage(float damage, GunType guntype) {
    if (guntype == GUN2) {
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
std::vector<std::unique_ptr<Projectile>> Enemy2::Shoot(const player& player, float currentTime) {
    std::vector<std::unique_ptr<Projectile>> projectiles;
    if (!alive || shootCooldown > 0 || !canShoot(player, currentTime)) {
        return projectiles;
    }
    shootCooldown = maxShootCooldown;
    float dx = player.posX - x;
    float dy = player.posY - y;
    float baseAngle = std::atan2(dy, dx);
    
    for (float angleOffset : {-0.1f, 0.0f, 0.1f}) { // here are the angle for the three projectiles. One towards the player 0.0 rad, one left -0.1 rad, one right 0.1 rad
        float angle = baseAngle + angleOffset;
        float tx = x + std::cos(angle);
        float ty = y + std::sin(angle);
        projectiles.push_back(std::make_unique<Projectile>(x, y, tx, ty, 9.0f, 1.0f));
    }
    
    return projectiles;
}
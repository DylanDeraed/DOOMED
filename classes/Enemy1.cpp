#include "Projectile.hpp"
#include "Enemy1.hpp"

Enemy1::Enemy1(float x, float y) : Enemies(x, y, ENEMY_TYPE1) {
    health = 10.0f; 
} // construtor

/*In my game, there are three enemy types and three gun types. Each enemy type can be killed by only the correct gun type
        Enemy type 1 is killed by gun type 1
        Enemy type 2 is killed by gun type 2
        Enemy type 3 is killed by gun type 3*/
bool Enemy1::Damage(float damage, GunType guntype) { //Enemy type 1 can only be kill by gun type 1
    if (guntype == GUN1) {
            health -= damage;
            if (health <= 0) { //die when health is 0 or below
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
std::vector<std::unique_ptr<Projectile>> Enemy1::Shoot(const player& player, float currentTime) {
        std::vector<std::unique_ptr<Projectile>> projectiles;
        if (!alive) {
            return projectiles;
        }
        if (shootCooldown > 0) {
            return projectiles;
        }
        if (!canShoot(player, currentTime)) {
            return projectiles;
        }
        shootCooldown = maxShootCooldown; //enemies shoot projectiles with a cooldown
        /*The enemy type 1 shoot one projectile towards the player. This projectile is added at the end of the enemyShooting vector with .push_back */ 
        projectiles.push_back(std::make_unique<Projectile>(x, y, player.posX, player.posY, 9.0f, 0.7f));
        return projectiles;
}

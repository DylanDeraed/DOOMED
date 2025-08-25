#include "Enemies.hpp"
#include "Player.hpp"
#include "Projectile.hpp"
#include <cmath>


Enemies::Enemies(float PosX, float PosY, EnemyType enemyType){
    x = PosX;
    y = PosY; 
    type = enemyType; 
    alive = true; 
    distance = 0.0f;
    health = 100.0f; 
    shootCooldown = 0.0f; 
    maxShootCooldown = 1.2f; 
    shootRange = 10.0f;
    lastShoot = 0.0f; 
} //constructor

Enemies::~Enemies(){ //destructor

}

void Enemies::update(const player& player) { //update the distance between the player and the enemies
    distance = DistanceToPlayer(player);   
    if (shootCooldown > 0) {
        shootCooldown -= 0.016f;
    }
}

bool Enemies::Damage(float damage, GunType gunType) { //check if enemy take damage from a specific gun
    return false;
}


std::vector<std::unique_ptr<Projectile>> Enemies::Shoot(const player& player, float currentTime) { //Enemy shooting projectiles
    return std::vector<std::unique_ptr<Projectile>>();
}

EnemyType Enemies::getType() const {
    return type;
}

bool Enemies::canShoot(const player& player, float currentTime) const { //enemy can only shoot if the player is close enough 
    float distance = DistanceToPlayer(player);
    if (distance > shootRange) {
        return false;
    }
    return true; // player is inside the shooting range thus shooting can happen
}

float Enemies::DistanceToPlayer(const player& player) const { //compute distance to player
    float dx = x - player.posX;
    float dy = y - player.posY;
    return std::sqrt(dx * dx + dy * dy);
}

#ifndef ENEMIES_HPP
#define ENEMIES_HPP
#include "GameType.hpp"
#include "Player.hpp"
#include <memory>

class player;
class Projectile;

class Enemies {
protected:
    EnemyType type;
    float health;
    float shootCooldown;        // time between two shots
    float maxShootCooldown;     // maximum cooldown time
    float shootRange;           // range at which enemy can shoot
    float lastShoot;        // time of last shot

public:
    
    float x, y; // enemies's positions
    bool alive; // the state of an enemy
    float distance; // distance between enemies and the player
    
    Enemies(float PosX, float PosY, EnemyType enemyType = ENEMY_TYPE1); // constructor
    virtual ~Enemies(); //destructor
    
    virtual void update(const player& player);
    virtual bool Damage(float damage, GunType gunType); // each enemy type is damaged by a specific gun type. This function check if you're using the correct one
    virtual std::vector<std::unique_ptr<Projectile>> Shoot(const player& player, float currentTime); // projectile shoots by the enemies
    
    EnemyType getType() const; // get the type of the enemy (1,2 or 3)
    bool canShoot(const player& player, float currentTime) const; //enemy can only shoot if the player is close enough 
    
protected:
    float DistanceToPlayer(const player& player) const; // compute distance to player
};

#endif

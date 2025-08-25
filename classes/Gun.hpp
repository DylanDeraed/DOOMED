#ifndef GUN_HPP
#define GUN_HPP
#include "GameType.hpp"
#include <string>
#include "Enemies.hpp"

class Gun {
protected:
    std::string name;
    float damage;
    float range;
    float fireRate;
    GunType type;
    
public:
    Gun(float damage, float range, float fireRate, GunType type); //constructor
    virtual ~Gun(); //destructor
    virtual void render() = 0;
    virtual void fire(); 
    float getDamage() const;
    float getRange() const;
    float getFireRate() const;
    GunType getType() const;
    virtual bool canDamageEnemy(EnemyType enemyType) const;
};

#endif
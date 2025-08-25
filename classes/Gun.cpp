#include "Gun.hpp"
#include <iostream>

Gun::Gun(float damage, float range, float fireRate, GunType type) : damage(damage), range(range), fireRate(fireRate), type(type) {
} //constructor

Gun::~Gun(){ //destructor
}

void Gun::fire() {
}

bool Gun::canDamageEnemy(EnemyType enemyType) const { //each gun can damage only specific type of enemy
    switch (type) { 
        case GUN1:
            return enemyType == ENEMY_TYPE1;
        case GUN2:
            return enemyType == ENEMY_TYPE2;
        case GUN3:
            return enemyType == ENEMY_TYPE3;
        default:
            return false;
    }
}

float Gun::getDamage() const {
     return damage; 
}
float Gun::getRange() const { 
    return range; 
}
float Gun::getFireRate() const { 
    return fireRate; 
}
GunType Gun::getType() const { 
    return type; 
}
#include "Projectile.hpp"
#include "Map.hpp"
#include "Player.hpp"
#include <cmath>

Projectile::Projectile(float startX, float startY, float targetX, float targetY, float Projspeed, float Projdamage) {
    speed = Projspeed; 
    damage = Projdamage; 
    active = true; 
    lifeTime = 0.0f;
    maxLifeTime = 15.0f;
    /*Here I initialize some properties of the projectiles that needs to be define when a projectile is created (where to go, have the correct speed and where to be created)*/
    dirX = targetX - startX; // compute the direction where the player is
    dirY = targetY - startY;
    normalizeDirection(); //normalize the direction

    float Offset = 0.6f; // projectile are created away from enemy position
    x = startX + dirX * Offset; //position of the projectiles
    y = startY + dirY * Offset;
}

Projectile::~Projectile() { //destructor
}

/*I need to normalize the direction because I want the projectile to be at constant speed whathever the distance with the player*/
void Projectile::normalizeDirection() { //this function normalize the direction vector 
    float magnitude = std::sqrt(dirX * dirX + dirY * dirY);
    if (magnitude > 1e-6f) { // to avoid division by 0
        dirX /= magnitude;
        dirY /= magnitude;
    }
}

void Projectile::update(float deltaTime, const Map& map) { //update function
    lifeTime += deltaTime; // update lifetime
    if (lifeTime >= maxLifeTime) {
        active = false;
        return;
    }
    float moveX = dirX * speed * deltaTime; // the projectile move at each time
    float moveY = dirY * speed * deltaTime;
    float newX = x + moveX;
    float newY = y + moveY;
    
    /* here I convert the position into a value of the grid in my 30x30 matrix that is my map
    std::floor round a number (https://en.cppreference.com/w/cpp/numeric/math/floor.html) 
    and static_cast<int> convert the number into an int (https://en.cppreference.com/w/cpp/language/static_cast.html)*/
    int gridX = static_cast<int>(std::floor(newX));
    int gridY = static_cast<int>(std::floor(newY));
    if (map.getvalue(gridX, gridY) != 0) { //check collisions with walls or player 
        active = false;
        return;
    }
    x = newX; // update position of the projectiles
    y = newY;
}

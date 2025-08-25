#ifndef PROJECTILE_HPP
#define PROJECTILE_HPP

class Map;
class player;

class Projectile {
public:
    float x, y;          
    float dirX, dirY;    
    float speed;          
    float damage;         
    bool active;  // true if the projectile is active
    float lifeTime;       
    float maxLifeTime; // if lifetime > maxlifetime it kills the projectile
public:    
    Projectile(float startX, float startY, float targetX, float targetY, float speed = 6.0f, float damage = 1.0f); //constructor
    ~Projectile(); //destructor
    void update(float deltaTime, const Map& map);
private:
    void normalizeDirection();
};

#endif

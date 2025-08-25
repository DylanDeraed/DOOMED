#include "Player.hpp"
#include "Gun.hpp"
#include "Map.hpp"
#include "MapValues.hpp"
#include "Enemies.hpp"
#include <cmath>
#include <iostream>


player::player(float x, float y, float dx, float dy){
    posX = x;
    posY = y;
    dirX = dx;
    dirY = dy;
    planeX = 0.0f;
    planeY = 0.66f; //this correspond to the FOV 
    moveSpeed = 0.045f;
    rotSpeed = 0.05;
} //constructor

player::~player() {
    // delete gun pointers
    for (Gun* gun : guns) {
        delete gun;
    }
    guns.clear();
}//destructor


/*I want to know if the distance between the player and the walls is lower than a minimum distance arbitrary defined.
To do this, I look at the map value in an short interval around the player (dx,dy). I get the map value of these squares then, if it is 1,
I compute the distance to the wall and check if this distance is lower than the mininimum distance |chatGPT|*/
bool player::WallDistMin(float x, float y, const Map& map, float minDist) {
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) { // loop over the short interval
            int checkX = int(x) + dx; // the position around the player
            int checkY = int(y) + dy;
            if (map.getvalue(checkX, checkY) == WALL) { //check if map value around player is a wall
                float DistancetowallX = checkX + 0.5f; // compute the distance to the wall
                float DistancetowallY = checkY + 0.5f;
                float dist = sqrt((x - DistancetowallX) * (x - DistancetowallX) +
                                  (y - DistancetowallY) * (y - DistancetowallY));
                if (dist < minDist) {
                    return true; // check if the distance is lower than the mininimum distance*
                }
            }
        }
    }
    return false;
}

void player::move(const Map& map, float dirX, float dirY) { //move player if no collision
    float newX = posX + dirX * moveSpeed; // move in the X and Y direction
    float newY = posY + dirY * moveSpeed;
    float Distmin = 0.5f; // minimum distance allowed between the player and the walls 
    int mapvalueX = map.getvalue(int(newX), int(posY));
    int mapvalueY = map.getvalue(int(posX), int(newY));
    // if there is a wall or a closed door then cannotMove is true 
    bool cannotMoveX = mapvalueX == WALL || (map.Door(int(newX), int(posY)) && !map.DoorOpen(int(newX), int(posY)));
    bool cannotMoveY = mapvalueY == WALL || (map.Door(int(posX), int(newY)) && !map.DoorOpen(int(posX), int(newY)));
    //if cannotMove is false and we are far enough from walls --> no collision, we can move
    if (!cannotMoveX && !WallDistMin(newX, posY, map, Distmin)) { //if the position is not a wall or is an open door, then no collision and we can move
        posX = newX;
    }
    if (!cannotMoveY && !WallDistMin(posX, newY, map, Distmin)) {
        posY = newY;
    }
}

// Rotate player and camera plane 
void player::rotate(float angle) {
    float oldDirX = dirX;
    float oldPlaneX = planeX;
    // to rotate I use the rotation matrix
    /*rotation matrix : 
       [x'  =  [cos(angle) -sin(angle)  [x
        y']    sin(angle)  cos(angle)]   y]
    */
    dirX = dirX * cos(angle) - dirY * sin(angle);
    dirY = oldDirX * sin(angle) + dirY * cos(angle);
    planeX = planeX * cos(angle) - planeY * sin(angle); // Rotate camera plane 
    planeY = oldPlaneX * sin(angle) + planeY * cos(angle);
}

void player::addGun(Gun* gun) { //add a gun to the player
    guns.push_back(gun);
}

// switch to the next gun in the list
void player::nextGun() {
    if (guns.empty()) {
        return; // to avoid problem if the player has no gun
    }
    currentGun = (currentGun + 1) % guns.size(); // weapon wheel
}

// switch to the previous gun in the list
void player::previousGun() {
    if (guns.empty()) {
        return; // to avoid problem if the player has no gun
    }
    currentGun = (currentGun + guns.size() - 1) % guns.size();
}

// get the current gun index the player have in hand
Gun* player::getCurrentGun() const {
    if (guns.empty()) { // to avoid problem if the player has no gun
        return nullptr;
    }
    return guns[currentGun];
}

// look if the current gun can damage the enemy
bool player::EnemyDamage(const Enemies* enemy) const {
    Gun* gun = getCurrentGun();
    if (gun && enemy) {
        return gun->canDamageEnemy(enemy->getType());
    }
    return false;
}
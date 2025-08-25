#ifndef PLAYER_HPP 
#define PLAYER_HPP
#include <iostream>
#include "Input.hpp"

class Map;
class Gun;
class Enemies;
class Enemy1;
class Enemy2;
class Enemy3;

class player {

    friend class Raycasting; //should change some of them 
    friend class render;
    friend class Game;
    friend class Enemies;
    friend class Enemy1;
    friend class Enemy2;
    friend class Enemy3;
    private:
        float posX, posY;      // Player position
        float dirX, dirY;      // Player direction
        float planeX, planeY;  // Camera plane 
        float moveSpeed;       // Player movement speed
        float rotSpeed;        // Player rotation speed
        std::vector<Gun*> guns; // list of pointers to guns
        /*I use pointers because of inheritance*/
        int currentGun;
    
    public:
        player(float x = 1.5f, float y = 1.5f, float dx = -1.0f, float dy = 0.0f); //constructor
        ~player(); //destructor 
        void move(const Map& map, float dirX, float dirY); // moving the player. Const Map& map is there to chekc collisions.
        void rotate(float angle); //rotate the camera
        bool WallDistMin(float x, float y, const Map& map, float minDist); // minimum distance between the walls and the player
        void addGun(Gun* gun); //add gun to the player
        void nextGun(); //switch gun
        void previousGun(); //switch gun
        Gun* getCurrentGun() const; //getter for the current gun (returns a pointer to the current gun)
        bool EnemyDamage(const Enemies* enemy) const; //to check if current gun can damage an enemy

};


#endif
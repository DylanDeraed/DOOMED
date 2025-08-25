#ifndef RAYCASTING_HPP
#define RAYCASTING_HPP
#include<iostream>
#include<vector>
#include<utility>
#include "Player.hpp"
#include "Map.hpp"

/* I create a structure to store the results of the ray casting. The idea is that I don't already know wich informations I will need out of the raycasting (if I add textures, ...).*/
struct OutputRaycasting {
    int mapvalue;
    float perpWallDist;
    int mapX, mapY;
    int side;
    float wallX; 
    bool Door;
    bool DoorOpen;
    std::vector<std::pair<float, float>> openDoorsEncountered; // Distance and wallX for open doors
};

class Raycasting{
    private:
        int screenWidth; //setup the size of the screen
        int screenHeight;
    public:
        Raycasting(int width, int height); //constructor that initializes a raycast for a screen dimensions.
        ~Raycasting();

        std::vector<OutputRaycasting> RaysComputation(const player& player, const Map& map); //compute the rays of light useful to render the different object such as the wall, doors, enemies, player, .... I use const because I don't want to modifie the player or the map and I used references to avoid copying the data for each run of the loop 

};

#endif
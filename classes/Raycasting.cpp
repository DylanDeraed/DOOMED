/*Source : https://lodev.org/cgtutor/raycasting.html#The_Basic_Idea_*/

#include <iostream>
#include "Raycasting.hpp"
#include "Map.hpp"
#include "MapValues.hpp"
#include <cmath>

Raycasting::Raycasting(int width, int height){
    screenWidth = width;
    screenHeight = height;
}//constructor 

Raycasting::~Raycasting(){
}

//define the function RaysComputation
std::vector<OutputRaycasting> Raycasting::RaysComputation(const player& Player, const Map& map){

    std::vector<OutputRaycasting> results(screenWidth); //initialize a struct that will store the results.

    /*Short explanation of the raycasting : We have a 2D grid where each square is associated to a number. If it is 0 it means that it is empty. If it is a positive integer then it means it is filled with a wall, a door, an enemy, .... The raycasting idea is to shoot a ray that will traveled from the player to the map and cover the entire FOV. If a ray encouter square with a positive integer, it computes the distance between the player and the object. It will then be used to render the object. The size of the object is computed from the distance. it creates a 3D impression but it is all 2D.*/

    //raycasting loop 
    for (int x = 0; x<screenWidth; x++){ //scan the screen horizontaly, shooting a ray each time
        OutputRaycasting output; //to store the results
        
        //position of the ray 
        float cameraX = 2 * x / (float)screenWidth - 1; //intersection between rays en camera plane in the x-coord of the screen (left side of the screen is -1, center 0 and right side +1)
        float rayDirX = Player.dirX + Player.planeX * cameraX; //direction of the rays
        float rayDirY = Player.dirY + Player.planeY * cameraX;

        //square of the grid the player is in 
        int mapX = int(Player.posX);
        int mapY = int(Player.posY);

        //distance to travel between each side by the rays 
        float sideDistX, sideDistY; //the initial distance between the first x/y sides 
        if(rayDirX == 0){
            rayDirX = 0.00001f;
        }; //to avoid division by 0
        if(rayDirY == 0){
            rayDirY = 0.00001f;
        };
        float deltaDistX = std::abs(1/rayDirX); //relative distance to the next side
        float deltaDistY = std::abs(1/rayDirY);

        //prepare some variable for the DDA algorithm
        int stepX, stepY; //storing if the ray has to do a step in the pos/neg x/y direction (either +1/-1)
        float perpWallDist; //to compute the length of the ray
        int hit = 0; //If a wall is hit
        int side; //if the hit occur on a x/y side (0/1)

        //compute the step and sideDist 
        if(rayDirX<0){ 
            stepX = -1;
            sideDistX = (Player.posX - mapX) * deltaDistX; //distance to the left side 
        }
        else {
            stepX = 1;
            sideDistX = (mapX + 1.0 - Player.posX) * deltaDistX; //distance to the right side
        }

        if(rayDirY < 0){
            stepY = -1;
            sideDistY = (Player.posY - mapY) * deltaDistY; //distance to the left side 
        }
        else {
            stepY = 1;
            sideDistY = (mapY + 1.0 - Player.posY) * deltaDistY; //distance to the right side
        }

        //perform the DDA
        int maxSteps = 1000; // to prevent infinite loops
        int stepCount = 0;
        while(hit == 0 && stepCount < maxSteps){ //the ray continue to step until it reaches an object 
            if(sideDistX < sideDistY){
                sideDistX += deltaDistX;
                mapX += stepX;
                side = 0;
            }
            else {
                sideDistY += deltaDistY;
                mapY += stepY;
                side = 1;
            }
            
            stepCount++;
            
            /* This is stopping the ray if they go out of bound by treating out of bound as a wall*/
            if(mapX < 0 || mapY < 0 || mapX >= Map::mapWidth || mapY >= Map::mapHeight) {
                hit = 1;
                output.mapvalue = 1; // define out of bound as wall
                output.Door = false;
                output.DoorOpen = false;
                break;
            }
            
            int mapValue = map.getvalue(mapX,mapY);
            
            // look if there is an open door 
            if(mapValue == DOOR && map.Door(mapX, mapY) && map.DoorOpen(mapX, mapY)) {
                // Calculate distance to this open door
                float doorDist;
                if(side == 0){ // x side
                    if (rayDirX != 0){
                        doorDist = (mapX - Player.posX + (1 - stepX) / 2) / rayDirX;
                    } else {
                        doorDist = 1e30f;
                    }
                } else { // y side
                    if (rayDirY != 0){
                        doorDist = (mapY - Player.posY + (1 - stepY) / 2) / rayDirY;
                    } else {
                        doorDist = 1e30f;
                    }
                }
                
                // Calculate texture coordinate for this door
                float doorWallX;
                if (side == 0) {
                    doorWallX = Player.posY + doorDist * rayDirY;
                } else {
                    doorWallX = Player.posX + doorDist * rayDirX;
                }
                doorWallX -= floor(doorWallX);
                
                // Store this open door
                output.openDoorsEncountered.push_back(std::make_pair(doorDist, doorWallX));
            }
            
            //Walls and closed doors can not be passed through
            if(mapValue == WALL || (mapValue == DOOR && (!map.Door(mapX, mapY) || !map.DoorOpen(mapX, mapY)))){
                hit = 1;
                output.mapvalue = mapValue; //store the result for rendering
                output.Door = map.Door(mapX, mapY);
                output.DoorOpen = output.Door ? map.DoorOpen(mapX, mapY) : false;
            }
        }
        
        /*This is to prevent bug. If we put 0 on the boundary of the map. It will treat this as a wall --> the boundary of the map has to be walls !*/
        if(stepCount >= maxSteps) {
            hit = 1;
            output.mapvalue = 1;
            output.Door = false;
            output.DoorOpen = false;
        }

        //compute and store the distance 
        if(side == 0){
            if (rayDirX != 0){
            perpWallDist = (mapX - Player.posX + (1 - stepX) / 2) / rayDirX;
            }
            else {
                perpWallDist = 1e30f; 
            }
        }
        else{
            if (rayDirY != 0){
            perpWallDist = (mapY - Player.posY + (1 - stepY) / 2) / rayDirY;
            }
            else{
                perpWallDist = 1e30f; 
            }
        }
        // limite to go against extreme values
        if (perpWallDist <= 0) {
            perpWallDist = 0.001f;
        }
        if (perpWallDist > 1000) {
            perpWallDist = 1000;
        }

        // the following compute the precise point where the ray hit the wall
        float wallX;
        if (side == 0) {
            wallX = Player.posY + perpWallDist * rayDirY;
        } else {
            wallX = Player.posX + perpWallDist * rayDirX;
        }
        wallX -= floor(wallX); // get a number [0,1]

        //store the other useful results 
        output.perpWallDist = perpWallDist;
        output.mapX = mapX;
        output.mapY = mapY;
        output.side = side;
        output.wallX = wallX;
        results[x] = output;
    }
    return results;
};


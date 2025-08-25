#include "Map.hpp"
#include <fstream> 
#include <sstream>
#include <iostream>

/* Source for loading files : https://www.w3schools.com/cpp/cpp_files.asp and https://cplusplus.com/reference/fstream/fstream/#google_vignette */

extern Map WorldMap;

Map::Map(const std::string& FilePath) { //Constructor
    // initialize door states array to false (all doors are closed)
    for (int y = 0; y < mapHeight; y++) {
        for (int x = 0; x < mapWidth; x++) {
            DoorStates[y][x] = false;
        }
    }
    
    /*if no level is load from files, I put an default map*/
    if (!loadFromFile(FilePath)) {
        std::cout << "level not loaded" << std::endl; // for debugging
        // the default map
        int Mapvalue[30][30] = {
            {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
            {1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,1,0,0,0,0,0,0,0,0,0,4,0,0,0,0,1,0,0,0,4,0,0,1,0,0,0,0,1},
            {1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,4,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,4,0,0,7,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,0,4,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,0,0,0,0,0,4,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,5,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
            {1,0,4,0,0,0,0,0,0,4,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,4,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1},
            {1,0,4,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,4,0,1,0,0,0,0,1,0,0,0,0,0,0,0,4,0,0,0,1},
            {1,1,0,0,1,0,0,0,1,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
            {1,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,4,0,0,0,4,0,0,0,0,1,1,1},
            {1,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,1,1},
            {1,0,0,0,1,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,1,0,0,1,1},
            {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,1,0,1,1},
            {1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1,2,1,1,1,1,1,1,1,1},
            {1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,1,1,1,0,1,1,1,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,1,0,0,8,0,9,1,0,0,1,1,1,0,1,0,0,0,0,1},
            {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}

    };
        
        //copy the default map value to the mapgrid
        for (int y = 0; y < mapHeight; y++) {
            for (int x = 0; x < mapWidth; x++) {
                Mapgrid[y][x] = Mapvalue[y][x];
            }
        }
    } else {
        std::cout << "level loaded" << std::endl; //for debugging
    }
}

Map::~Map(){ //destructor
}

bool Map::loadFromFile(const std::string& FilePath) {
    std::ifstream file(FilePath); //load the file 
    if (!file.is_open()) { //print an error if file does not load
        std::cout << "loadfromfile failed"<< std::endl;
        return false;
    }
    std::string line; 
    bool Mapinfo = false;
    int row = 0;
    for (int y = 0; y < mapHeight; y++) { // initialize with the mapgrid with zeros
        for (int x = 0; x < mapWidth; x++) {
            Mapgrid[y][x] = 0;
        }
    }
    /*This while loop will read the file line by line. Find the part in the file that contains the mapvalues and put them into Mapgrid at the correct place. At the end, we have a Mapgrif with the correct map value and thus our level. This is called Parsing (ref: https://www.youtube.com/watch?v=CAqX8YT4lHI)
    The first thing we do is skipping lines until we reach the map section starting with MAP:. Then we read all the mapvalues and put them into Mapgrid. To finish, we stop the while loop when we got out of the map section.*/
    
    while (std::getline(file, line)) { // this while loop reads the file line by line
        if (line.empty() || line[0] == '#') { // skip comments # and empty lines 
            continue;
        }
        if (line == "MAP:") { //find map section
            Mapinfo = true;
            continue;
        }
        if (Mapinfo && (line == "END")) { //stop when see "END"
            break;
        }
        if (Mapinfo && row < mapHeight) { // parse data
            std::stringstream stream(line); //it is a buffer to store the line
            std::string chunk;
            int col = 0;
            
            while (std::getline(stream, chunk, ',') && col < mapWidth) { 
                Mapgrid[row][col] = std::stoi(chunk); // std::stoi interpret the string as an integer | https://en.cppreference.com/w/cpp/string/basic_string/stol
                col++;
            }
            row++;
        }
    }
    file.close();
    return true;
}

int Map::getvalue(int x, int y) const{ 
    if (x < 0 || x >= mapWidth || y < 0 || y >= mapHeight){ // Out of the map is a wall
        return WALL;
    }
    else {
        return Mapgrid[y][x];
    }
}

int Map::getWidth() const { 
    return mapWidth; 
}

int Map::getHeight() const { 
    return mapHeight; 
}

bool Map::Door(int x, int y) const { // tell me where there are doors 
    if (x < 0 || x >= mapWidth || y < 0 || y >= mapHeight) {
        return false;
    }
    return Mapgrid[y][x] == DOOR; // Check if map value is a door
}

bool Map::DoorOpen(int x, int y) const { // get the door state (open/close)
    return DoorStates[y][x];
}

void Map::ChangeDoorState(int x, int y) { //change the state of a door
    if (x >= 0 && x < mapWidth && y >= 0 && y < mapHeight && Door(x, y)) {
        DoorStates[y][x] = !DoorStates[y][x];
    }
}

#ifndef MAP_HPP
#define MAP_HPP
#include <string>
#include "MapValues.hpp"

class Map {
    public:
        static const int mapWidth = 30; // setup the size of the map
        static const int mapHeight = 30;
        int Mapgrid[mapHeight][mapWidth]; // 2D array representing the map
        bool DoorStates[mapHeight][mapWidth]; // to know if a door is open or closed

        Map(const std::string& FilePath); // constructor for loading from file
        ~Map(); //destructor
        int getWidth() const;
        int getHeight() const;
        int getvalue(int x, int y) const; //getvalue is const (I will be able to call it on a const map object)
        bool Door(int x, int y) const; // check if a mapvalue is a door (=2)
        bool DoorOpen(int x, int y) const; // check if a door is open
        void ChangeDoorState(int x, int y); // change door to open or close
    private:
        bool loadFromFile(const std::string& FilePath); // load level from file
};

#endif

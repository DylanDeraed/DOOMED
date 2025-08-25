/* MAIN REFERENCES : 

    DOOM github : https://github.com/id-Software/DOOM/tree/master
    Raycasting :  https://lodev.org/cgtutor/raycasting.html#The_Basic_Idea_
                  https://github.com/naezith/wolf3d-clone/blob/master/main.cpp
    GLUT : https://ogldev.org
    openGL tutorials : https://learnopengl.com
    Game design : Game Engine Black Book (Doom) 
    ChatGPT : used both for ideas (indicated in the corresponding classes and functions) and for error handeling. It helped me also
    with global architecture of the code and naming of variables or functions.
    GDC (on Youtube)

*/

#include <iostream>
#include <GLUT/glut.h>
#include "classes/Game.hpp"

int main(int argc, char** argv) {
    std::cout << "DOOMED is starting" << std::endl;
    Game game(1024, 768); //start the game
    game.initWindow(argc, argv);
    game.init(); 
    game.run();
    return 0;
}
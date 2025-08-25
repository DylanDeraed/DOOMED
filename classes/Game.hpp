#ifndef GAME_HPP
#define GAME_HPP
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <GLUT/glut.h>
#include "Player.hpp"
#include "Map.hpp"
#include "Input.hpp"
#include "Raycasting.hpp"
#include "Render.hpp"
#include "Menu.hpp"
#include "MainMenu.hpp"
#include "LevelMenu.hpp"
#include "Gun.hpp"
#include "Enemies.hpp"
#include "Gun1.hpp"
#include "Gun2.hpp"
#include "Gun3.hpp"
#include "Enemy1.hpp"
#include "Enemy2.hpp"
#include "Enemy3.hpp"
#include "VictoryMenu.hpp"
#include "LevelManager.hpp"
#include "Texture.hpp"
#include "Projectile.hpp"
#include "HUD.hpp"
#include "PauseMenu.hpp"

enum GameState { // all the state of the game
    STATE_MENU,
    STATE_LEVEL_SELECT,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_VICTORY,
};

class Game {
private:
    int screenWidth;
    int screenHeight;
    const char windowTitle[7] = "DOOMED";
    GameState currentState;
    GameState previousState; 
    /*Here I am using smart pointers to call for the different classes.
    Usefull for memory because all the pointers take the same amount of space.
    Smart pointers is nice because it delete itself (compare to basic pointers that
    has been used in other classes)*/
    std::unique_ptr<player> Player;
    std::unique_ptr<Input> input;
    std::unique_ptr<Map> map;
    std::unique_ptr<Raycasting> raycasting;
    std::unique_ptr<render> renderer;
    std::unique_ptr<MainMenu> mainMenu;
    std::unique_ptr<LevelMenu> levelMenu;
    std::unique_ptr<VictoryMenu> victoryMenu;
    std::unique_ptr<LevelManager> levelManager;
    std::unique_ptr<Texture> texture;
    std::unique_ptr<HUD> hud;
    std::unique_ptr<PauseMenu> pauseMenu;
    std::vector<std::unique_ptr<Enemies>> gameEnemies;
    std::vector<std::unique_ptr<Projectile>> enemyProjectiles;
    float lastFrameTime;
    float gameStartTime;
    float gameTime;
    /*I add this door timing because when you presse the button. it will open and close 
    too rapidly*/
    float doorCooldown;
    float LastDoorTime;
    float levelStartTime;
    float levelCompletionTime;
    float pausedTime; // time while paused
    float pauseStartTime; // when pause start
    bool timerPaused; // to know if the timer is paused
    std::vector<float> personalBests;  
    std::string pbFile;         
    bool checkpointActive;           
    float checkpointX, checkpointY;        
    std::vector<std::pair<int, int>> checkpointPositions; // all the checkpoint positions in a level
    std::vector<bool> checkpointsActivated; // all the checkpoints activated
    float shootCooldown;
    bool Parrying;           
    float parryStartTime;   
    float parryDuration; // how long can we parry
    float parryCooldown;
    float maxParryCooldown;
    bool ParryPressed;
    
    // Static instance for GLUT callbacks
    static Game* instance;

public:
    Game(int width = 1024, int height = 768); //constructor
    ~Game(); //destructor
    
    void init();
    void run();
    void update();
    void render();
    void keyDown(unsigned char key, int x, int y); //to navigate
    void keyUp(unsigned char key, int x, int y);
    void specialKeyDown(int key, int x, int y);
    void specialKeyUp(int key, int x, int y);
    void changeGameState(GameState newState); //travel between menus and game
    void updateTimer(); //to manage the time in the game 
    void resetTimer();

    /*these are functions necessary for GLUT. The reason is that GLUT functions to initalize a windows (etc) accept function in C format
    thus we define these functions that will serve as arguments for the GLUT ones (https://stackoverflow.com/questions/18550818/glut-code-in-c-with-classes). 
    I learned that GLUT is not really used anymore and that it is better to look for glfw or freeGLUT but at this point I will not change
    These callback function comes from ChatGPT*/
    static void displayCallback(); 
    static void keyDownCallback(unsigned char key, int x, int y);
    static void keyUpCallback(unsigned char key, int x, int y);
    static void specialKeyDownCallback(int key, int x, int y);
    static void specialKeyUpCallback(int key, int x, int y);
    static void timerCallback(int value);

    void initWindow(int argc, char** argv); //create a window with GLUT
    void initMenu();
    void initPauseMenu();
    void initLevelMenu();
    void initHUD();
    void initWeapons();
    void initTextures();
    void loadLevel();
    void startLevel();
    void Levelcomplete();
    void updateMovement(); 
    void updateWeapon();
    void updateEnemies();
    void updateProjectiles(); 
    void updateShooting();
    void updateParry(); 
    void victoryCondition();
    void renderHUD();
    void nextLevel();
    void restartLevel();
    void respawn();   
    void toMainMenu(); 
    void toLevelSelect();
    void initCheckpoints();    
    void checkpointActivation(); 
    void activateCheckpoint(int checkpointIndex); 
    float getCurrentLevelTime() const;
    void loadPB();
    void savePB();
    void updatePB(int levelIndex, float completionTime);
    float getPB(int levelIndex) const;
    Enemies* findClosestEnemy();
    void DoorInteraction();
    void Parry();                
    bool ParryWindow() const;     
    bool canParry() const;           
    void resetParry();

    
};

#endif

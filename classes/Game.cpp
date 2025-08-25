#include "Game.hpp"
#include "MapValues.hpp"
#include <cmath>
#include <algorithm>
#include <fstream>
#include <iostream>

Game* Game::instance = nullptr; // Static instance for GLUT callbacks (chatGPT)

Game::Game(int width, int height){ //constructor
    instance = this;
    screenWidth = width; 
    screenHeight = height; 
    currentState = STATE_MENU; 
    previousState = STATE_MENU;
    gameTime = 0.0f;
    doorCooldown = 0.3f;
    LastDoorTime = 0.0f;
    levelStartTime = 0.0f; 
    levelCompletionTime = 0.0f; 
    pausedTime = 0.0f; 
    pauseStartTime = 0.0f; 
    timerPaused = false;
    shootCooldown = 0.0f;
    pbFile = "best_times.txt";
    checkpointActive = false;
    checkpointX = 0.0f; 
    checkpointY = 0.0f;
    Parrying = false;
    parryStartTime = 0.0f; 
    parryDuration = 0.5f;
    parryCooldown = 0.0f;
    maxParryCooldown = 1.0f;
    ParryPressed = false; 
    gameStartTime = glutGet(GLUT_ELAPSED_TIME)/1000.0f;
    lastFrameTime = gameStartTime;
    Player = std::make_unique<player>(1.5f, 1.5f, -1.0f, 0.0f);
    input = std::make_unique<Input>();
    map = std::make_unique<Map>("levels/level1.txt");
    raycasting = std::make_unique<Raycasting>(width, height);
    renderer = std::make_unique<class render>(width, height);
    mainMenu = std::make_unique<MainMenu>();
    levelMenu = std::make_unique<LevelMenu>();
    victoryMenu = std::make_unique<VictoryMenu>();
    levelManager = std::make_unique<LevelManager>();
    texture = std::make_unique<Texture>();
    hud = std::make_unique<HUD>();
    pauseMenu = std::make_unique<PauseMenu>();
}

Game::~Game() { // destructor
    savePB();
    gameEnemies.clear();
    enemyProjectiles.clear();
    checkpointPositions.clear();
    checkpointsActivated.clear();
    personalBests.clear();
}

void Game::init() { //initialize everything
        initTextures();        
        initWeapons();
        initMenu();
        initPauseMenu();
        initLevelMenu();
        initHUD();
        loadPB();
}

/*the following function is used to create a window with GLUT
https://www.lighthouse3d.com/tutorials/glut-tutorial/initialization/ */
void Game::initWindow(int argc, char** argv) { 
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); //GLUT_DOUBLE (double buffer window) | GLUT_RGBA (RGBA window)
    glutInitWindowSize(screenWidth, screenHeight); 
    glutCreateWindow(windowTitle); 
}

void Game::initWeapons() { //init weapons
    Player->addGun(new gun1());
    Player->addGun(new gun2());
    Player->addGun(new gun3());
}

void Game::loadLevel() { // load level, player, enemies, guns, checkpoints
    int levelNumber = levelManager->getCurrentLevel()+1; //load level
    std::string levelFilePath = "levels/level" + std::to_string(levelNumber) + ".txt";
    map = std::make_unique<Map>(levelFilePath); //similar to new Map(levelFilePath) but wasn't working
    enemyProjectiles.clear(); 
    gameEnemies = levelManager->createEnemiesForCurrentLevel(*map); //load enemies
    std::pair<float,float> startPos = levelManager->getPlayerStartPosition(*map); //load player position
    Player = std::unique_ptr<player>(new player(startPos.first, startPos.second, -1.0f, 0.0f));
    initWeapons(); //add weapons
    initCheckpoints(); //add checkpoints
}

void Game::startLevel() { // functions that initialize everything when starting a level
    resetTimer();
    resetParry();     
    parryCooldown = 0.0f; 
    changeGameState(STATE_PLAYING);
    float currentTime = glutGet(GLUT_ELAPSED_TIME)/1000.0f;
    lastFrameTime = currentTime;
}

void Game::Levelcomplete() { // when a level is complete
    levelCompletionTime = getCurrentLevelTime(); //look if it is a new pb
    int currentLevel = levelManager->getCurrentLevel();
    float PB = getPB(currentLevel); 
    bool NewBest = PB < 0 || levelCompletionTime < PB;
    if (NewBest){
        updatePB(currentLevel, levelCompletionTime);
    }
    victoryMenu->setCompletionTime(levelCompletionTime); //victory screen
    victoryMenu->setCurrentLevel(levelManager->getCurrentLevel()+1);
    bool Next = (levelManager->getCurrentLevel() + 1) < levelManager->getTotalLevels(); //tell us if there is a next level
    victoryMenu->setNextLevel(Next); //for button purposes 
    victoryMenu->setPB(getPB(currentLevel), true, NewBest);
    victoryMenu->reset();
    changeGameState(STATE_VICTORY);
}

void Game::nextLevel() {
    bool Next = (levelManager->getCurrentLevel() + 1) < levelManager->getTotalLevels(); //look if there is a next level
    if (Next) { //reset input and load it
        input->resetAllKeys();
        levelManager->nextLevel();
        loadLevel();
        startLevel();
    } else {
        toMainMenu();
    }
}

void Game::restartLevel() {
    input->resetAllKeys(); //reset input and restart the level
    loadLevel();
    startLevel();
}

void Game::toMainMenu() {
    changeGameState(STATE_MENU);
}

void Game::toLevelSelect() {
    changeGameState(STATE_LEVEL_SELECT);
}

float Game::getCurrentLevelTime() const { //get the current time on the HUD by taking into account the pause
    if (currentState == STATE_PLAYING) {
        float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
        return (currentTime - levelStartTime) - pausedTime;
    } else if (currentState == STATE_PAUSED && timerPaused) {
        return (pauseStartTime - levelStartTime) - pausedTime;
    }
    return levelCompletionTime;
}

void Game::resetTimer() {
    levelStartTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    pausedTime = 0.0f;
    pauseStartTime = 0.0f;
    timerPaused = false;
}

void Game::initTextures() {
        renderer->setTexture(texture.get());
        texture->loadWallTexture("textures/wall1.png");
        texture->loadGunTexture("textures/Gun1.png", 0);
        texture->loadGunTexture("textures/Gun2.png", 1);
        texture->loadGunTexture("textures/Gun3.png", 2);
        texture->loadGunFiringTexture("textures/Gun1Firing.png", 0);
        texture->loadGunFiringTexture("textures/Gun2Firing.png", 1);
        texture->loadGunFiringTexture("textures/Gun3Firing.png", 2);
        texture->loadEnemyTexture("textures/Enemy1.png", 0);
        texture->loadEnemyTexture("textures/Enemy2.png", 1);
        texture->loadEnemyTexture("textures/Enemy3.png", 2);
        texture->loadProjectileTexture("textures/projectile.png");
        texture->loadDoorClosedTexture("textures/door_closed.png");
        texture->loadDoorOpenTexture("textures/door_open.png");
        texture->loadShieldTexture("textures/shield.png");
        texture->loadFlagTexture("textures/flag.png");
        texture->loadVictoryTexture("textures/victory.png");
}


void Game::initMenu() {
    mainMenu->loadBackgroundTexture("Images/Menu1.png");
    mainMenu->addButton(0.0f, -0.1f, 0.6f, 0.15f, "START GAME");
    mainMenu->addButton(0.0f, -0.4f, 0.6f, 0.15f, "SELECT LEVEL");
    mainMenu->addButton(0.0f, -0.7f, 0.6f, 0.15f, "QUIT");
}

void Game::initPauseMenu() {
    pauseMenu->loadBackgroundTexture("Images/Pause.png");
    pauseMenu->addButton(0.0f, -0.1f, 0.6f, 0.15f, "CONTINUE");
    pauseMenu->addButton(0.0f, -0.4f, 0.6f, 0.15f, "MAIN MENU");
}

void Game::initLevelMenu() {
    levelMenu->loadBackgroundTexture("Images/Menu1.png");
    levelMenu->addButton(0.0f, 0.4f, 0.5f, 0.12f, "LEVEL 1");
    levelMenu->addButton(0.0f, 0.2f, 0.5f, 0.12f, "LEVEL 2");
    levelMenu->addButton(0.0f, 0.0f, 0.5f, 0.12f, "LEVEL 3");
    levelMenu->addButton(0.0f, -0.2f, 0.5f, 0.12f, "LEVEL 4");
    levelMenu->addButton(0.0f, -0.4f, 0.5f, 0.12f, "LEVEL 5");
    levelMenu->addButton(0.0f, -0.7f, 0.5f, 0.12f, "BACK");
}

void Game::initHUD() {
    hud->setScreenSize(screenWidth, screenHeight);
}

void Game::run() { // (https://www.lighthouse3d.com/tutorials/glut-tutorial/)
    glutDisplayFunc(displayCallback);
    glutKeyboardFunc(keyDownCallback); //process keyboard events
    glutKeyboardUpFunc(keyUpCallback);
    glutSpecialFunc(specialKeyDownCallback); //for special key 
    glutSpecialUpFunc(specialKeyUpCallback);
    glutTimerFunc(16, timerCallback, 0); //redraw the screen every 16ms (to have a 60FPS gamre : 1000ms/60FPS = 16.7ms)
    glutMainLoop(); //event loop (infinit loop that let event following each other)
}

void Game::update() {
    float currentTime = glutGet(GLUT_ELAPSED_TIME)/1000.0f; //timing
    gameTime = currentTime - lastFrameTime;
    lastFrameTime = currentTime;
    
    if (currentState == STATE_PLAYING) { //update everything only if playing
        updateMovement();
        checkpointActivation();
        updateWeapon();
        updateShooting();
        updateParry();
        updateEnemies();
        updateProjectiles();
        victoryCondition();
    }
}


void Game::updateMovement() {
    if (currentState = STATE_PLAYING) {
        float playerDirX = Player->dirX;  //player direction
        float playerDirY = Player->dirY; 
        float playerRotSpeed = Player->rotSpeed;

        if (input->KeyPressed(INPUT_UP)) { //go forward
            Player->move(*map, playerDirX, playerDirY);
        }
        if (input->KeyPressed(INPUT_DOWN)) { //go backward
            Player->move(*map, -playerDirX, -playerDirY);
        }
        if (input->KeyPressed(INPUT_STRAFE_LEFT)) { //strafe left
            float strafeX = -playerDirY;
            float strafeY = playerDirX;
            Player->move(*map, strafeX, strafeY);
        }
        if (input->KeyPressed(INPUT_STRAFE_RIGHT)) { //strafe right
            float strafeX = playerDirY;
            float strafeY = -playerDirX;
            Player->move(*map, strafeX, strafeY);
        }
        if (input->KeyPressed(INPUT_LEFT)) { //rotate left
            Player->rotate(playerRotSpeed);
        }
        if (input->KeyPressed(INPUT_RIGHT)) { //rotate right
            Player->rotate(-playerRotSpeed);
        }

        //for the door not to open/close too rapidly
        float currenTime = glutGet(GLUT_ELAPSED_TIME) /1000.0f;
        bool interaction = input->KeyPressed(INPUT_INTERACT);
        if (interaction && (currenTime-LastDoorTime>doorCooldown)) {
            DoorInteraction();
            input->setKeyState(INPUT_INTERACT, false);
            LastDoorTime = currenTime;
        }
    }
}

void Game::updateWeapon() { //to change weapons
    if (input->KeyPressed(INPUT_NEXT_WEAPON)) {
        Player->nextGun();
        input->setKeyState(INPUT_NEXT_WEAPON, false);
    }
    if (input->KeyPressed(INPUT_PREV_WEAPON)) {
        Player->previousGun();
        input->setKeyState(INPUT_PREV_WEAPON, false);
    }
}

void Game::updateShooting() {
    if (shootCooldown > 0) {
        shootCooldown -= 0.016f; //cooldown
    }
    bool fire = input->KeyPressed(INPUT_FIRE);
    bool canFire = fire && shootCooldown <= 0; //fire condition
    if (canFire) {
        Gun* currentGun = Player->getCurrentGun();
        if (currentGun) {
            currentGun->fire();
            shootCooldown = currentGun->getFireRate();
            Enemies* closestEnemy = findClosestEnemy();
            if (closestEnemy && Player->EnemyDamage(closestEnemy)) {
                closestEnemy->Damage(currentGun->getDamage(), currentGun->getType());
            } else {
                std::cout << "no enemies to be killed " << std::endl; //debugging
            }
        }
    }
}

void Game::DoorInteraction() { 
    float playerX = Player->posX; //player position
    float playerY = Player->posY;
    for (int dy = -1; dy <= 1; dy++) { //look at a radius around the player (ChatGPT)
        for (int dx = -1; dx <= 1; dx++) {
            int checkX = static_cast<int>(playerX) + dx;
            int checkY = static_cast<int>(playerY) + dy;
            if (map->Door(checkX, checkY)) {
                float doorCenterX = checkX + 0.5f;
                float doorCenterY = checkY + 0.5f;
                float distance = sqrt((playerX - doorCenterX) * (playerX - doorCenterX) + (playerY - doorCenterY) * (playerY - doorCenterY));
                if (distance <= 1.5f) {
                    map->ChangeDoorState(checkX, checkY);
                    return; 
                }
            }
        }
    }
}


void Game::updateEnemies() { //get enemies distances and shooting
    float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    for (std::unique_ptr<Enemies>& enemy : gameEnemies) {
        if (enemy->alive) {
            enemy->update(*Player); //get the distance between enemies and player
            float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
            std::vector<std::unique_ptr<Projectile>> Projectiles = enemy->Shoot(*Player, currentTime);
            for (std::unique_ptr<Projectile>& proj : Projectiles) {
                enemyProjectiles.push_back(std::move(proj));
            }
        }
    }
}

void Game::updateProjectiles() { //chatGPT gave me the idea of using iterators
    static float lastUpdateTime = 0.0f;
    float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    float gameTime = currentTime - lastUpdateTime;
    lastUpdateTime = currentTime;

    for (auto it = enemyProjectiles.begin(); it != enemyProjectiles.end(); ) {
        bool killProj = false;
        (*it)->update(gameTime, *map); //update lifetime
        if (!(*it)->active) { //if time > lifetime or hit a wall  
            killProj = true;
        } 
        if (!killProj) { //collision with player
            float dx = (*it)->x - Player->posX;
            float dy = (*it)->y - Player->posY;
            float distance = sqrt(dx * dx + dy * dy);
            if (distance < 0.3f) { 
                if (ParryWindow()) {
                    killProj = true;
                } else {
                    respawn();
                    return; 
                }
            }
        }
        if (killProj) { //remove projectiles
            it = enemyProjectiles.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::victoryCondition() { //victory condition is to rache the victory place (map value 9)
    int playerX = static_cast<int>(Player->posX);
    int playerY = static_cast<int>(Player->posY);
    if (map->getvalue(playerX, playerY) == VICTORY) { //the conditions
        Levelcomplete();
    }
}

Enemies* Game::findClosestEnemy() {
    Gun* currentGun = Player->getCurrentGun();
    Enemies* closestEnemy = nullptr;
    float closestDist = currentGun->getRange();
    float playerX = Player->posX;  // player position 
    float playerY = Player->posY;
    float playerDirX = Player->dirX;
    float playerDirY = Player->dirY;
    for (std::unique_ptr<Enemies>& enemy : gameEnemies) {
        if (!enemy->alive) {
            continue;
        }
        float dx = enemy->x - playerX; //distance between player and enemies
        float dy = enemy->y - playerY;
        float distance = std::sqrt(dx*dx + dy*dy);
        if (distance < closestDist) {
            float enemyDirX = dx/distance; // normalize (https://www.reddit.com/r/gamedev/comments/5j1guk/can_i_know_the_angle_of_a_normalized_vector/)
            float enemyDirY = dy/distance;
            float dotProduct = enemyDirX * playerDirX + enemyDirY * playerDirY; //(a . b = cos(angle) because normalize direction)
            if (dotProduct > 0.99f) { //check if the enemie is inside the cône 
                closestDist = distance;
                closestEnemy = enemy.get();
            }
        }
    }
    return closestEnemy;
}

void Game::render() {
    renderer->clear();
    std::vector<OutputRaycasting> raycastingResults;
    std::vector<Enemies*> rawEnemyPointers; //chatGPT
    std::vector<Enemies*> rawEnemyPointers2;
    std::string pauseTitle, continueText, mainMenuText, instructions;
    
    switch (currentState) {
        case STATE_PLAYING:
            raycastingResults = raycasting->RaysComputation(*Player, *map); // do raycasting and render
            renderer->renders(raycastingResults, *Player);
            rawEnemyPointers.clear(); // convert into raw pointer because we don't want to transfert ownership
            for (const auto& enemy : gameEnemies) {
                rawEnemyPointers.push_back(enemy.get());
            }
            renderer->renderEnemies(*Player, rawEnemyPointers, renderer->zBuffer);
            renderer->renderCheckpointFlags(*Player, checkpointPositions);
            renderer->renderProjectiles(*Player, enemyProjectiles);
            renderer->renderVictoryFlag(*Player, *map);
            if (ParryWindow()) { // render shield instead of gun when parrying
                renderer->renderShield();
            } else {
                renderer->renderGun(*Player, gameTime, input->KeyPressed(INPUT_FIRE));
            }
            renderHUD(); // render HUD
            break;
        case STATE_MENU:
            mainMenu->render();
            break;
        case STATE_LEVEL_SELECT:
            levelMenu->render();
            break;
        case STATE_PAUSED:
            pauseMenu->render();
            break;
        case STATE_VICTORY:
            victoryMenu->render();
            break;
    }
    glutSwapBuffers();
}


void Game::changeGameState(GameState newState) { //manage timer when changing state
    GameState oldState = currentState;
    previousState = currentState;
    currentState = newState;
    if (oldState == STATE_MENU && newState == STATE_PLAYING) {
        resetTimer();
    }

}

void Game::updateTimer() { //chatGPT (for callback function)
    if (currentState == STATE_PLAYING) {
        float currentTime = glutGet(GLUT_ELAPSED_TIME)/1000.0f;
        gameTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        update();
    }
    glutPostRedisplay(); //redraw the window
    glutTimerFunc(16, timerCallback, 0);
}

void Game::keyDown(unsigned char key, int x, int y) { //manage pressing a key
    if (currentState == STATE_PLAYING) {
        switch (key) {
            case 'w': case 'W':
                input->setKeyState(INPUT_UP, true);
                break;
            case 's': case 'S':
                input->setKeyState(INPUT_DOWN, true);
                break;
            case 'a': case 'A':
                input->setKeyState(INPUT_STRAFE_LEFT, true);
                break;
            case 'd': case 'D':
                input->setKeyState(INPUT_STRAFE_RIGHT, true);
                break;
            case ' ':
                input->setKeyState(INPUT_FIRE, true);
                break;
            case 'g': case 'G': 
                input->setKeyState(INPUT_INTERACT, true);
                break;
            case 'v': case 'V': 
                input->setKeyState(INPUT_PARRY, true);
                break;
            case 27: // ESC 
                changeGameState(STATE_PAUSED);
                break;
            case 'q': case 'Q':
                input->setKeyState(INPUT_PREV_WEAPON, true);
                break;
            case 'e': case 'E':
                input->setKeyState(INPUT_NEXT_WEAPON, true);
                break;
            case 'r': case 'R':
                restartLevel();
                break;
        }
    }
    else if (currentState == STATE_MENU) {
        switch (key) {
            case 13: // pressing enter 
                {
                    int selectedButton = mainMenu->getHighlightedButton();
                    if (selectedButton == 0) { // START GAME button
                        levelManager->chooseLevel(0); // Start level 1
                        loadLevel();
                        startLevel();
                    } else if (selectedButton == 1) { // SELECT LEVEL button
                        toLevelSelect();
                    } else if (selectedButton == 2) { // QUIT button
                        exit(0);
                    }
                    glutPostRedisplay(); //redraw the screen
                }
                break;
            case 27: // pressing ESC
                exit(0);
                break;
        }
    }
    else if (currentState == STATE_LEVEL_SELECT) {
        switch (key) {
            case 13: // pressing Enter
                {
                    int selectedLevel = levelMenu->handleKeyEnter(); //return the number of the level
                    if (selectedLevel == -1) { //back button
                        toMainMenu();
                    } else {
                        levelManager->chooseLevel(selectedLevel - 1); //start the selected level
                        loadLevel();
                        startLevel();
                    }
                    glutPostRedisplay();
                }
                break;
            case 27: // pressing ESC
                toMainMenu();
                break;
        }
    }
    else if (currentState == STATE_PAUSED) {
        switch (key) {
            case 13: // Enter key
                {
                    int selectedButton = pauseMenu->handleKeyEnter();
                    if (selectedButton == 0) { // continue button
                        changeGameState(STATE_PLAYING);
                    } else if (selectedButton == 1) { //main menu button
                        toMainMenu();
                    }
                    glutPostRedisplay();
                }
                break;
            case 27: // pressing ESC
                changeGameState(STATE_PLAYING);
                break;
        }
    }
    else if (currentState == STATE_VICTORY) {
        switch (key) {
            case 13: // pressing Enter 
                {
                    int selectedButton = victoryMenu->handleKeyEnter();
                    if (selectedButton == 0){
                        nextLevel();
                    } else if (selectedButton == 1) {
                        restartLevel();
                    } else if (selectedButton == 2){
                        toMainMenu();
                    }
                    glutPostRedisplay();
                }
                break;
            case 27: // pressing ESC
                toMainMenu();
                break;
        }
    }
}

void Game::keyUp(unsigned char key, int x, int y) {   
    if (currentState == STATE_PLAYING) {
        switch (key) {
            case 'w': case 'W':
                input->setKeyState(INPUT_UP, false);
                break;
            case 's': case 'S':
                input->setKeyState(INPUT_DOWN, false);
                break;
            case 'a': case 'A':
                input->setKeyState(INPUT_STRAFE_LEFT, false);
                break;
            case 'd': case 'D':
                input->setKeyState(INPUT_STRAFE_RIGHT, false);
                break;
            case ' ':
                input->setKeyState(INPUT_FIRE, false);
                break;
            case 'g': case 'G': 
                input->setKeyState(INPUT_INTERACT, false);
                break;
            case 'v': case 'V': 
                input->setKeyState(INPUT_PARRY, false);
                break;
            case 'q': case 'Q':
                input->setKeyState(INPUT_PREV_WEAPON, false);
                break;
            case 'e': case 'E':
                input->setKeyState(INPUT_NEXT_WEAPON, false);
                break;
        }
    }
}

void Game::specialKeyDown(int key, int x, int y) { //arrows
    if (currentState == STATE_MENU) {
        switch (key) {
            case GLUT_KEY_UP:
                mainMenu->handleKeyUp();
                glutPostRedisplay();
                break;
            case GLUT_KEY_DOWN:
                mainMenu->handleKeyDown();
                glutPostRedisplay();
                break;
        }
    }
    else if (currentState == STATE_LEVEL_SELECT) {
        switch (key) {
            case GLUT_KEY_UP:
                levelMenu->handleKeyUp();
                glutPostRedisplay();
                break;
            case GLUT_KEY_DOWN:
                levelMenu->handleKeyDown();
                glutPostRedisplay();
                break;
        }
    }
    else if (currentState == STATE_PAUSED) {
        switch (key) {
            case GLUT_KEY_UP:
                pauseMenu->handleKeyUp();
                glutPostRedisplay();
                break;
            case GLUT_KEY_DOWN:
                pauseMenu->handleKeyDown();
                glutPostRedisplay();
                break;
        }
    }
    else if (currentState == STATE_VICTORY) {
        switch (key) {
            case GLUT_KEY_UP:
                victoryMenu->handleKeyUp();
                glutPostRedisplay();
                break;
            case GLUT_KEY_DOWN:
                victoryMenu->handleKeyDown();
                glutPostRedisplay();
                break;
        }
    }
    else if (currentState == STATE_PLAYING) {
        switch (key) {
            case GLUT_KEY_UP:
                input->setKeyState(INPUT_UP, true);
                break;
            case GLUT_KEY_DOWN:
                input->setKeyState(INPUT_DOWN, true);
                break;
            case GLUT_KEY_LEFT:
                input->setKeyState(INPUT_LEFT, true);
                break;
            case GLUT_KEY_RIGHT:
                input->setKeyState(INPUT_RIGHT, true);
                break;
        }
    }
}

void Game::specialKeyUp(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:
            input->setKeyState(INPUT_UP, false);
            break;
        case GLUT_KEY_DOWN:
            input->setKeyState(INPUT_DOWN, false);
            break;
        case GLUT_KEY_LEFT:
            input->setKeyState(INPUT_LEFT, false);
            break;
        case GLUT_KEY_RIGHT:
            input->setKeyState(INPUT_RIGHT, false);
            break;
    }
}

/*For the GLUT functions (ChatGPT)*/
void Game::displayCallback() {
    instance->render();
}
void Game::keyDownCallback(unsigned char key, int x, int y) {
    instance->keyDown(key, x, y);
}
void Game::keyUpCallback(unsigned char key, int x, int y) {
    instance->keyUp(key, x, y);
}
void Game::specialKeyDownCallback(int key, int x, int y) {
    instance->specialKeyDown(key, x, y);
}
void Game::specialKeyUpCallback(int key, int x, int y) {
    instance->specialKeyUp(key, x, y);
}
void Game::timerCallback(int value) {
    instance->updateTimer();
}


void Game::renderHUD() { 
    float Timepass = getCurrentLevelTime(); //current time
    int currentLevel = levelManager->getCurrentLevel(); //best time
    float PB = getPB(currentLevel);
    hud->updateInfo(Timepass, levelManager->getCurrentLevel() + 1, PB);
    hud->render();
}


void Game::loadPB() { //PB file
    std::ifstream file(pbFile);
    personalBests.clear();
    std::string line;
    int levelIndex = 0;
    while (std::getline(file, line) && levelIndex < 100) { 
        float time = std::stof(line); //stof -> string to float
        personalBests.push_back(time);
        levelIndex++;
    }
    file.close();
}

void Game::savePB() {
    std::ofstream file(pbFile);
    for (float time : personalBests) {
        file << std::fixed << std::setprecision(2) << time << std::endl; //ChatGPT
    }
    file.close();
}

void Game::updatePB(int levelIndex, float completionTime) {
    while (personalBests.size() <= levelIndex) {
        personalBests.push_back(-1.0f); //create a new space in the vector
    }
    if (personalBests[levelIndex] < 0 || completionTime < personalBests[levelIndex]) { //update
        personalBests[levelIndex] = completionTime;
        savePB();
    }
}

float Game::getPB(int levelIndex) const {
    if (levelIndex < personalBests.size()) {
        return personalBests[levelIndex];
    }
    return -1.0f;
}


void Game::updateParry() {
    float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    if (parryCooldown > 0) {
        parryCooldown -= 0.016f; 
        if (parryCooldown <= 0) {
            parryCooldown = 0.0f;
        }
    }
    bool parryPressed = input->KeyPressed(INPUT_PARRY); //true if parry key is pressed
    /*here I used chatGPT because I wanted to have the shield triggering for a certain amount of time
    even if I continue pressing the button. ChatGPT told me to add !ParryPressed*/
    if (parryPressed && !ParryPressed && canParry()) {
        Parry();
    }
    if (Parrying) { //update
        if (currentTime - parryStartTime > parryDuration) {
            resetParry();
        } 
    }
    ParryPressed = parryPressed;
}

void Game::Parry() {
    if (!canParry()) {
        return;
    }
    Parrying = true;
    parryStartTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    parryCooldown = maxParryCooldown;
 
}

bool Game::ParryWindow() const {
    if (!Parrying) {
        return false;
    }
    float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    return (currentTime - parryStartTime) <= parryDuration; //true if we are still in the time interval where we can parry
}

bool Game::canParry() const {
    if(!Parrying && parryCooldown <= 0) {
        return true;
    } else {
        return false;
    }
}

void Game::resetParry() {
    Parrying = false;
    parryStartTime = 0.0f;
}


void Game::initCheckpoints() {
    checkpointPositions.clear();
    checkpointsActivated.clear();
    checkpointActive = false;
    for (int y = 0; y < 30; y++) { //parsing the map to see where are the checkpoints
        for (int x = 0; x < 30; x++) {
            if (map->getvalue(x, y) == CHECKPOINT) {
                checkpointPositions.push_back(std::make_pair(x, y));
                checkpointsActivated.push_back(false);
            }
        }
    }
}

void Game::checkpointActivation() {
    int playerX = static_cast<int>(Player->posX); //player position
    int playerY = static_cast<int>(Player->posY);
    for (int i = 0; i < checkpointPositions.size(); i++) { //check if the player 
        if (checkpointPositions[i].first == playerX && checkpointPositions[i].second == playerY) {
            if (!checkpointsActivated[i]) {
                activateCheckpoint(i);
            }
        }
    }
}

void Game::activateCheckpoint(int checkpointIndex) {
    checkpointsActivated[checkpointIndex] = true;
    checkpointActive = true;
    checkpointX = checkpointPositions[checkpointIndex].first; 
    checkpointY = checkpointPositions[checkpointIndex].second;  
}

void Game::respawn() {
    if (checkpointActive) {
        Player->posX = checkpointX;
        Player->posY = checkpointY;
        enemyProjectiles.clear();
        Parrying = false;
        parryCooldown = 0.0f;
    } else {
        restartLevel();
    }    
}


#include "LevelManager.hpp"
#include "Enemy1.hpp"
#include "Enemy2.hpp"
#include "Enemy3.hpp"
#include "Map.hpp"
#include "MapValues.hpp"
#include <iostream>

LevelManager::LevelManager() {
    currentLevel = 0;
}

LevelManager::~LevelManager(){
}

bool LevelManager::loadLevel(int level) {
    if (level >= 0 && level < numberLevels) {
        currentLevel = level;
        return true;
    }
    return false;
}

void LevelManager::nextLevel() {
    if (currentLevel < numberLevels - 1) {
        currentLevel++;
    }
}

void LevelManager::previousLevel() {
    if (currentLevel > 0) {
        currentLevel--;
    }
}

void LevelManager::restartLevel() {
    loadLevel(currentLevel);
}

void LevelManager::chooseLevel(int level) {
    loadLevel(level);
}

int LevelManager::getCurrentLevel() const {
    return currentLevel;
}

int LevelManager::getTotalLevels() const {
    return numberLevels;
}

/*chatGPT*/
std::vector<std::unique_ptr<Enemies>> LevelManager::createEnemiesForCurrentLevel(const Map& map) const {
    std::vector<std::unique_ptr<Enemies>> enemies;
    for (int y = 0; y < 30; y++) { //search throught the map
        for (int x = 0; x < 30; x++) {
            int value = map.getvalue(x, y);
            
            if (value == ENEMY1) {
                enemies.push_back(std::make_unique<Enemy1>(x + 0.5f, y + 0.5f));
            }
            else if (value == ENEMY2) {
                enemies.push_back(std::make_unique<Enemy2>(x + 0.5f, y + 0.5f));
            }
            else if (value == ENEMY3) {
                enemies.push_back(std::make_unique<Enemy3>(x + 0.5f, y + 0.5f));
            }
        }
    }
    return enemies;
}

std::pair<float, float> LevelManager::getPlayerStartPosition(const Map& map) const {
    for (int y = 0; y < 30; y++) {  //search throught the map
        for (int x = 0; x < 30; x++) {
            if (map.getvalue(x, y) == PLAYER_START) {
                float playerX = x;
                float playerY = y;
                return {playerX, playerY};
            }
        }
    }
    
    // if no player start position --> setup a default default position
    return {1.5f, 1.5f};
}

std::vector<std::pair<int, int>> LevelManager::getCheckpointPositions(const Map& map) const {
    std::vector<std::pair<int, int>> checkpoints;
    for (int y = 0; y < 30; y++) {  //search throught the map
        for (int x = 0; x < 30; x++) {
            if (map.getvalue(x, y) == CHECKPOINT) {
                checkpoints.push_back(std::make_pair(x, y));
            }
        }
    }
    return checkpoints;
}
std::pair<int, int> LevelManager::getVictoryPosition(const Map& map) const {
    std::pair<int, int> victory(-1, -1); //I init the pair 
    for (int y = 0; y < 30; y++) {
        for (int x = 0; x < 30; x++) {
            if (map.getvalue(x, y) == VICTORY) {
                victory = std::make_pair(x, y);
                return victory;
            }
        }
    }
    return victory; //it will return the initial value if no victory 
}

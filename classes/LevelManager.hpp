#ifndef LEVEL_MANAGER_HPP
#define LEVEL_MANAGER_HPP
#include <memory>
#include <vector>
#include "Enemies.hpp"
#include "Map.hpp"

class LevelManager {
    private:
        int currentLevel; 
        const int numberLevels = 5;
        
    public:
        LevelManager();
        ~LevelManager();
        int getTotalLevels() const;
        bool loadLevel(int level);
        void nextLevel();
        void previousLevel();
        void restartLevel();
        void chooseLevel(int level);
        int getCurrentLevel() const; 
        std::vector<std::unique_ptr<Enemies>> createEnemiesForCurrentLevel(const Map& map) const;
        std::pair<float, float> getPlayerStartPosition(const Map& map) const;
        std::vector<std::pair<int, int>> getCheckpointPositions(const Map& map) const;
        std::pair<int, int> getVictoryPosition(const Map& map) const;
};

#endif

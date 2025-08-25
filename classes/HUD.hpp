#ifndef HUD_HPP
#define HUD_HPP
#include "Menu.hpp"
#include <string>

class HUD : public Menu {
private:
    int screenWidth;
    int screenHeight;
    float currentTime;
    int enemiesKilled;
    int totalEnemies;
    int currentLevel;
    float bestTime; 
    std::string formatTime(float timeSeconds) const;

public:
    HUD();
    ~HUD() override;
    void render() override;
    void handleKeyUp() override {} // no need to handel key   
    void handleKeyDown() override {}     
    int handleKeyEnter() override { return -1; } 
    void setScreenSize(int width, int height);
    void updateInfo(float time, int level, float bestTime = -1.0f);
};

#endif

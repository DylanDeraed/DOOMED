#ifndef VICTORYSCREEN_HPP
#define VICTORYSCREEN_HPP
#include "Menu.hpp"
#include <vector>

class VictoryMenu : public Menu {
private:
    std::vector<Button> buttons;
    int selectedIndex = 0;
    float completionTime;
    int currentLevel;
    bool NextLevel;
    float bestTime;
    bool PersonalBest;
    bool NewBest;

public:
    VictoryMenu();
    ~VictoryMenu() override = default;
    
    void reset();
    void setCompletionTime(float time);
    void setCurrentLevel(int level);
    void setNextLevel(bool Next);
    void setPB(float bestTime, bool PersoBest, bool New);
    void render() override;
    void handleKeyUp() override;
    void handleKeyDown() override;
    int handleKeyEnter() override;
};

#endif

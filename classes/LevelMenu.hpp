#ifndef LEVELMENU_HPP
#define LEVELMENU_HPP
#include "Menu.hpp"

class LevelMenu : public Menu {
public:
    LevelMenu(); //constructor
    ~LevelMenu() override; //destructor
    void render() override;
    void handleKeyUp() override;
    void handleKeyDown() override;
    int handleKeyEnter() override;
};

#endif

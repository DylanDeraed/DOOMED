#ifndef MAINMENU_HPP
#define MAINMENU_HPP
#include "Menu.hpp"

class MainMenu : public Menu { 
public:
    MainMenu(); // constructor
    ~MainMenu() override; // destructor
    void render() override;
    void handleKeyUp() override; 
    void handleKeyDown() override;
    int handleKeyEnter() override;
};

#endif
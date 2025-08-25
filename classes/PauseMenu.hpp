#ifndef PAUSEMENU_HPP
#define PAUSEMENU_HPP
#include "Menu.hpp"

class PauseMenu : public Menu { 
public:
    PauseMenu(); //constructor
    ~PauseMenu() override; //destructor 
    void render() override;
    void handleKeyUp() override;
    void handleKeyDown() override;
    int handleKeyEnter() override; 
};

#endif

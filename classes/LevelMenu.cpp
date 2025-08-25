#include "LevelMenu.hpp"
#include <GLUT/glut.h>
#include <iostream>

LevelMenu::LevelMenu() {// constructor
    highlightedButton = 0; 
}

LevelMenu::~LevelMenu() {// destructor
}

void LevelMenu::render() {
    clearScreen(0.1f, 0.1f, 0.2f, 1.0f);
    orthographicProjection();
    renderBackground();
    enableBlending();
    for (size_t i = 0; i < buttons.size(); i++) {
        Button& btn = buttons[i];
        bool isHighlighted = (static_cast<int>(i) == highlightedButton);
        renderCommonButton(btn.x, btn.y, btn.width, btn.height, btn.text, isHighlighted);
    }
    disableBlending();
    undoProjection();
}

void LevelMenu::handleKeyUp() {
    if (buttons.empty()) {
        return;
    }
    if (highlightedButton == -1) {
        highlightedButton = 0;
    } else {
        highlightedButton = (highlightedButton + buttons.size() - 1) % buttons.size();
    }
}

void LevelMenu::handleKeyDown() {
    if (buttons.empty()) {
        return;
    }
    if (highlightedButton == -1) {
        highlightedButton = 0;
    } else {
        highlightedButton = (highlightedButton + 1) % buttons.size();
    }
}

int LevelMenu::handleKeyEnter() {
    if (highlightedButton >= 0 && highlightedButton < 5) {
        return highlightedButton + 1; //it returns the level number
    } 
    else if (highlightedButton == static_cast<int>(buttons.size() - 1)) {
        return -1; // Return -1 for back button
    }
    
    return -1; // default
}

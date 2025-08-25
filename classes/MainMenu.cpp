#include "MainMenu.hpp"
#include <GLUT/glut.h>
#include <iostream>

MainMenu::MainMenu() { // constructor
}

MainMenu::~MainMenu() { // destructor
}

void MainMenu::render() {
    clearScreen(0.0f, 0.0f, 0.0f, 1.0f);
    orthographicProjection();
    renderBackground();
    enableBlending();
    for (size_t i = 0; i < buttons.size(); i++) {
        Button& btn = buttons[i];
        bool isHighlighted = (btn.isHighlighted || i == highlightedButton);
        renderCommonButton(btn.x, btn.y, btn.width, btn.height, btn.text, isHighlighted);
    }
    disableBlending();
    undoProjection();
}

void MainMenu::handleKeyUp() {
    if (buttons.empty()) { // if no button above, do nothing
        return; 
    }
    if (highlightedButton == -1) { // if no button selected, select the first one
        highlightedButton = 0;
    } else {
        highlightedButton = (highlightedButton + buttons.size() - 1) % buttons.size();
    } //button.size is used for cyclicity and non-negativity
}

void MainMenu::handleKeyDown() {
    if (buttons.empty()) {
        return;
    }
    if (highlightedButton == -1) {
        highlightedButton = 0;
    } else {
        highlightedButton = (highlightedButton + 1) % buttons.size();
    }
}

int MainMenu::handleKeyEnter() {
    return highlightedButton >= 0 ? highlightedButton : -1; // it returns the index of the highlighted button
}
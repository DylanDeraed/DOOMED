#include "PauseMenu.hpp"
#include <GLUT/glut.h>
#include <iostream>

PauseMenu::PauseMenu() {
    highlightedButton = 0;
}

PauseMenu::~PauseMenu() {
}

void PauseMenu::render() {
    clearScreen(0.0f, 0.0f, 0.0f, 0.0f); // Transparent background
    orthographicProjection();
    renderBackground();
    enableBlending();
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow title
    for (size_t i = 0; i < buttons.size(); i++) {
        Button& btn = buttons[i];
        bool isHighlighted = (i == highlightedButton);
        renderCommonButton(btn.x, btn.y, btn.width, btn.height, btn.text, isHighlighted);
    }
    disableBlending();
    undoProjection();
}

void PauseMenu::handleKeyUp() {
    if (buttons.empty()) {
        return;
    }
    if (highlightedButton == -1) {
        highlightedButton = 0;
    } else {
        highlightedButton = (highlightedButton + buttons.size() - 1) % buttons.size();
    }
}

void PauseMenu::handleKeyDown() {
    if (buttons.empty()) {
        return;
    }
    if (highlightedButton == -1) {
        highlightedButton = 0;
    } else {
        highlightedButton = (highlightedButton + 1) % buttons.size();
    }
}

int PauseMenu::handleKeyEnter() {
    return highlightedButton >= 0 ? highlightedButton : -1;
}


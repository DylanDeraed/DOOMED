#include "HUD.hpp"
#include <GLUT/glut.h>
#include <iostream>
#include <iomanip>
#include <sstream>

HUD::HUD() {
    screenWidth = 800; 
    screenHeight = 600;
    currentTime = 0.0f;
    enemiesKilled = 0;
    totalEnemies = 0; 
    currentLevel = 1;
    bestTime = -1.0f;
}

HUD::~HUD() {
}

void HUD::setScreenSize(int width, int height) {
    screenWidth = width;
    screenHeight = height;
}

void HUD::updateInfo(float time, int level, float pb) {
    currentTime = time;
    currentLevel = level;
    bestTime = pb;
}

void HUD::render() { // render the HUD
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, screenWidth, 0, screenHeight, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    enableBlending();
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);

    glBegin(GL_QUADS); // the black square
        glVertex2i(10, screenHeight - 100);
        glVertex2i(280, screenHeight - 100);
        glVertex2i(280, screenHeight - 10);
        glVertex2i(10, screenHeight -10);
    glEnd();

    // the info on the HUD
    glColor3f(1.0f, 1.0f, 1.0f); // time
    glRasterPos2i(20, screenHeight - 60);
    std::string timerText = "Time: " + formatTime(currentTime);
    for (char c : timerText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glColor3f(0.8f, 1.0f, 0.8f); // best time
    glRasterPos2i(20, screenHeight - 80);
    std::string bestTimeText;
    if (bestTime > 0) {
        bestTimeText = "Best: " + formatTime(bestTime);
    } else {
        bestTimeText = "Best: --:--:--";
    }
    for (char c : bestTimeText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    glColor3f(1.0f, 1.0f, 1.0f); // the level
    glRasterPos2i(20, screenHeight - 30);
    std::string levelText = "Level " + std::to_string(currentLevel);
    for (char c : levelText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    disableBlending();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

std::string HUD::formatTime(float timeSeconds) const { // chatGPT
    int minutes = static_cast<int>(timeSeconds) / 60;
    int seconds = static_cast<int>(timeSeconds) % 60;
    int centiseconds = static_cast<int>((timeSeconds - static_cast<int>(timeSeconds)) * 100);
    
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << minutes << ":" << std::setfill('0') << std::setw(2) << seconds << "." << std::setfill('0') << std::setw(2) << centiseconds;
    return oss.str();
}

#include "Gun2.hpp"
#include <GLUT/glut.h>
#include <iostream>

gun2::gun2() : Gun( 50.0f, 5.0f, 1.2f, GUN2) {
}

void gun2::render() { 
    glColor3f(0.8f, 0.0f, 0.0f);  // red
    glBegin(GL_QUADS);
        glVertex2f(0.2f, -0.7f); //barrel part
        glVertex2f(-0.2f, -0.7f);
        glVertex2f(-0.2f, -0.5f);
        glVertex2f(0.2f, -0.5f);
        
        glVertex2f(0.1f, -0.9f); //handel part
        glVertex2f(-0.1f, -0.9f);
        glVertex2f(-0.1f, -0.7f);
        glVertex2f(0.1f, -0.7f);
    glEnd();
}
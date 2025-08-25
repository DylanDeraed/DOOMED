#include "Gun3.hpp"
#include <GLUT/glut.h>
#include <iostream>

gun3::gun3() : Gun( 35.0f, 12.0f, 0.3f, GUN3){
}

void gun3::render() { 
    glColor3f(0.0f, 0.0f, 0.8f);  // blue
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
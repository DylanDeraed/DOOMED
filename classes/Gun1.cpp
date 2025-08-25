#include "Gun1.hpp"
#include <GLUT/glut.h>
#include <iostream> 

gun1::gun1() : Gun(25.0f, 8.0f, 0.5f, GUN1) {
} //constructor

void gun1::render() { 
    glColor3f(0.0f, 0.8f, 0.0f);  // green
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
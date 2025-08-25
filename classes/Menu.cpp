#define STB_IMAGE_IMPLEMENTATION
#include "Menu.hpp"
#include <iostream>
#include "../stb_image.h"

Menu::Menu() { // constructor
    highlightedButton = 0; 
    backgroundTexture = 0;
} 

Menu::~Menu() { // destructor
    if (backgroundTexture != 0) {
        glDeleteTextures(1, &backgroundTexture);
        backgroundTexture = 0;
    }
}

/*the following two functions are there to perform an orthographic projection. This used to draw 2D overlay
on a 3D game. found the idea here : https://stackoverflow.com/questions/2571402/how-to-use-glortho-in-opengl
and documentation here : https://registry.khronos.org/OpenGL-Refpages/gl2.1/xhtml/glOrtho.xml */
void Menu::orthographicProjection() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
}

void Menu::undoProjection() {
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void Menu::enableBlending() { // for transparency of certain textures (https://learnopengl.com/Advanced-OpenGL/Blending)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Menu::disableBlending() {
    glDisable(GL_BLEND);
}

/*https://freeglut.sourceforge.net/docs/api.php#FontRendering + chatGPT*/
void Menu::renderText(const std::string& text, float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale * 0.001f, scale * 0.001f, 1.0f); 
    for (char c : text) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
    }
    glPopMatrix();
}

void Menu::clearScreen(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

/*this functions is there to load the image on the background of the menu. I saw the image as a texture and 
used Opengl to render it. For that I followed two tutorial that can be found here : https://open.gl/textures 
and here : https://learnopengl.com/Getting-started/Textures */
bool Menu::loadBackgroundTexture(const char* filename) {
    
    if (backgroundTexture != 0) { //delete texture 
        glDeleteTextures(1, &backgroundTexture);
        backgroundTexture = 0;
    }
    
    glGenTextures(1, &backgroundTexture); // generate a texture
    glBindTexture(GL_TEXTURE_2D, backgroundTexture); //bound our generated texture to a 2D array (rectangle of pixels)
    
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // setup the texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); // GL_TEXTURE_WRAP_S is texture behavior when outside in x (S) or y(T)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // GL_CLAMP_TO_EDGE I choose to clamp the texture to the edge

    /*here we load the image that will be used for the background of the menu. To load an image I use
    stb_image (suggested by chatGPT) and a tutorial found here : https://solarianprogrammer.com/2019/06/10/c-programming-reading-writing-images-stb_image-libraries/ */
    int width, height, channels;  // load an image with the stb_image library
    unsigned char* image = stbi_load(filename, &width, &height, &channels, 3);

    if (image == NULL) { // debuging for image not loading 
        std::cout << "not loading the image" << std::endl;
        return false;
    }
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image); // load the texture
    stbi_image_free(image); // clean up the image
    return true;
}

/*https://nehe.gamedev.net/tutorial/texture_mapping/12038/*/
void Menu::renderBackground() {
    if (backgroundTexture != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, backgroundTexture);
        glColor3f(1.0f, 1.0f, 1.0f); 
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(-1.0f, -1.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(1.0f, -1.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(1.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(-1.0f, 1.0f);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    }
}

void Menu::renderCommonButton(float x, float y, float width, float height, const std::string& text, bool isHighlighted) { //chatGPT
    if (isHighlighted) { //different colors depending on the state of the button
        glColor4f(1.0f, 0.5f, 0.0f, 0.8f);  // Orange-red for highlighted button
    } else {
        glColor4f(0.7f, 0.3f, 0.0f, 0.7f);  // Dark orange-red for normal button
    }
    glBegin(GL_QUADS); //draw buttons
    glVertex2f(x - width/2, y - height/2);
    glVertex2f(x + width/2, y - height/2);
    glVertex2f(x + width/2, y + height/2);
    glVertex2f(x - width/2, y + height/2);
    glEnd();
    
    glColor3f(1.0f, 1.0f, 1.0f); //draw text
    glRasterPos2f(x - 0.12f, y - 0.01f); // position of the text
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

int Menu::getHighlightedButton() const { 
    return highlightedButton; 
}

void Menu::addButton(float x, float y, float width, float height, const std::string& text) {
    buttons.push_back(Button(x, y, width, height, text));
}
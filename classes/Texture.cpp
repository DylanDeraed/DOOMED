#include "Texture.hpp"
#include "../stb_image.h"
#include <iostream>

Texture::Texture() {
    wallTextures = 0; 
    floorTexture = 0; 
    ceilingTexture = 0;
    doorClosedTexture = 0; 
    doorOpenTexture = 0; 
    projectileTexture = 0;
    shieldTexture = 0;
    flagTexture = 0; 
    victoryTexture = 0;
    gunTextures.fill(0);
    gunFiringTextures.fill(0);
    enemyTextures.fill(0);
}

Texture::~Texture() {
    for (GLuint& texture : gunTextures) {
        cleanupTexture(texture);
    }
    for (GLuint& texture : gunFiringTextures) {
        cleanupTexture(texture);
    }
    for (GLuint& texture : enemyTextures) {
        cleanupTexture(texture);
    }
    cleanupTexture(wallTextures);
    cleanupTexture(floorTexture);
    cleanupTexture(ceilingTexture);
    cleanupTexture(doorClosedTexture);
    cleanupTexture(doorOpenTexture);
    cleanupTexture(projectileTexture);
    cleanupTexture(shieldTexture);
    cleanupTexture(flagTexture);
    cleanupTexture(victoryTexture);
}

/*this functions is there to load the image on the background of the menu. I saw the image as a texture and 
used Opengl to render it. For that I followed two tutorial that can be found here : https://open.gl/textures 
and here : https://learnopengl.com/Getting-started/Textures */
bool Texture::loadTexture(const std::string& filename, GLuint& textureID) {
    glGenTextures(1, &textureID); //generate
    glBindTexture(GL_TEXTURE_2D, textureID); //bind
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); //parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    /*here we load the image that will be used for the background of the menu. To load an image I use
    stb_image (suggested by chatGPT) and a tutorial found here : 
    https://solarianprogrammer.com/2019/06/10/c-programming-reading-writing-images-stb_image-libraries/ */
    int width, height, channels; //load image
    unsigned char* data = stbi_load(filename.c_str(), &width, &height, &channels, 0);
    
    if (!data) {
        std::cout << "texture not working" << std::endl; //debugging
        return false;
    }
    
    GLenum format; // is there transparency or not or grayscale ?
    if (channels == 4) {
        format = GL_RGBA;
    } else if (channels == 3) {
        format = GL_RGB;
    } else if (channels == 1) {
        format = GL_LUMINANCE;
    } else {
        std::cout << "errors with channels" << std::endl;
        stbi_image_free(data);
        return false;
    }
    
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data); //image to texture
    stbi_image_free(data); //free GPU

    return true;
}

void Texture::cleanupTexture(GLuint& textureID) {
    if (textureID != 0) {
        glDeleteTextures(1, &textureID);
        textureID = 0;
    }
}



// wall texture
bool Texture::loadWallTexture(const std::string& filename) {
    cleanupTexture(wallTextures);
    return loadTexture(filename, wallTextures);
}

void Texture::bindWallTexture() const {
    if (wallTextures != 0) {
        glBindTexture(GL_TEXTURE_2D, wallTextures);
    }
}


// gun texture
bool Texture::loadGunTexture(const std::string& filename, int gunType) {
    cleanupTexture(gunTextures[gunType]);
    return loadTexture(filename, gunTextures[gunType]);
}

GLuint Texture::getGunTexture(int gunType) const {
    return gunTextures[gunType];
}

void Texture::bindGunTexture(int gunType) const {
    if (gunTextures[gunType] != 0) {
        glBindTexture(GL_TEXTURE_2D, gunTextures[gunType]);
    }
}

// gun firing texture
bool Texture::loadGunFiringTexture(const std::string& filename, int gunType) {
    cleanupTexture(gunFiringTextures[gunType]);
    return loadTexture(filename, gunFiringTextures[gunType]);
}

GLuint Texture::getGunFiringTexture(int gunType) const {
    return gunFiringTextures[gunType];
}

void Texture::bindGunFiringTexture(int gunType) const {
    if (gunFiringTextures[gunType] != 0) {
        glBindTexture(GL_TEXTURE_2D, gunFiringTextures[gunType]);
    }
}

// enemy texture
bool Texture::loadEnemyTexture(const std::string& filename, int enemyType) {
    cleanupTexture(enemyTextures[enemyType]);
    return loadTexture(filename, enemyTextures[enemyType]);
}

GLuint Texture::getEnemyTexture(int enemyType) const {
    return enemyTextures[enemyType];
}

void Texture::bindEnemyTexture(int enemyType) const {
    if (enemyTextures[enemyType] != 0) {
        glEnable(GL_BLEND); //blending is used for transparency
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindTexture(GL_TEXTURE_2D, enemyTextures[enemyType]);
    }
}

// door texture
bool Texture::loadDoorClosedTexture(const std::string& filename) {
    std::cout << "Loading closed door texture from: " << filename << std::endl;
    cleanupTexture(doorClosedTexture);
    return loadTexture(filename, doorClosedTexture);
}

bool Texture::loadDoorOpenTexture(const std::string& filename) {
    std::cout << "Loading open door texture from: " << filename << std::endl;
    cleanupTexture(doorOpenTexture);
    return loadTexture(filename, doorOpenTexture);
}

void Texture::bindDoorClosedTexture() const {
    if (doorClosedTexture != 0) {
        glBindTexture(GL_TEXTURE_2D, doorClosedTexture);
    }
}

void Texture::bindDoorOpenTexture() const {
    if (doorOpenTexture != 0) {
        glBindTexture(GL_TEXTURE_2D, doorOpenTexture);
    }
}

// projectile texture 
bool Texture::loadProjectileTexture(const std::string& filename) {
    cleanupTexture(projectileTexture);
    return loadTexture(filename, projectileTexture);
}

GLuint Texture::getProjectileTexture() const {
    return projectileTexture;
}

void Texture::bindProjectileTexture() const {
    if (projectileTexture != 0) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindTexture(GL_TEXTURE_2D, projectileTexture);
    }
}

// shield texture
bool Texture::loadShieldTexture(const std::string& filename) {
    cleanupTexture(shieldTexture);
    return loadTexture(filename, shieldTexture);
}

void Texture::bindShieldTexture() const {
    if (shieldTexture != 0) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindTexture(GL_TEXTURE_2D, shieldTexture);
    }
}

GLuint Texture::getShieldTexture() const {
    return shieldTexture;
}

// flag texture 
bool Texture::loadFlagTexture(const std::string& filename) {
    cleanupTexture(flagTexture);
    return loadTexture(filename, flagTexture);
}

void Texture::bindFlagTexture() const {
    if (flagTexture != 0) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindTexture(GL_TEXTURE_2D, flagTexture);
    }
}

GLuint Texture::getFlagTexture() const {
    return flagTexture;
}

// victory texture
bool Texture::loadVictoryTexture(const std::string& filename) {
    cleanupTexture(victoryTexture);
    return loadTexture(filename, victoryTexture);
}

void Texture::bindVictoryTexture() const {
    if (victoryTexture != 0) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindTexture(GL_TEXTURE_2D, victoryTexture);
    }
}

GLuint Texture::getVictoryTexture() const {
    return victoryTexture;
}
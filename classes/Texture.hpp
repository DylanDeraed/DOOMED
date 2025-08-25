#ifndef TEXTURE_HPP
#define TEXTURE_HPP
#include <GLUT/glut.h>
#include <string>
#include <array>

class Texture {
private:
    GLuint wallTextures;
    GLuint floorTexture;
    GLuint ceilingTexture;
    std::array<GLuint, 3> gunTextures;        
    std::array<GLuint, 3> gunFiringTextures;  
    std::array<GLuint, 3> enemyTextures;  
    GLuint doorClosedTexture;
    GLuint doorOpenTexture;
    GLuint projectileTexture;
    GLuint shieldTexture;
    GLuint flagTexture;
    GLuint victoryTexture; 
    
public:
    Texture(); //constructor
    ~Texture(); //destructor
    
    bool loadWallTexture(const std::string& filename);
    bool loadGunTexture(const std::string& filename, int gunType);
    bool loadGunFiringTexture(const std::string& filename, int gunType);
    bool loadEnemyTexture(const std::string& filename, int enemyType);
    bool loadDoorClosedTexture(const std::string& filename);
    bool loadDoorOpenTexture(const std::string& filename);
    bool loadProjectileTexture(const std::string& filename);
    bool loadShieldTexture(const std::string& filename);
    bool loadFlagTexture(const std::string& filename);
    bool loadVictoryTexture(const std::string& filename);
    GLuint getGunTexture(int gunType) const;
    GLuint getGunFiringTexture(int gunType) const;
    GLuint getEnemyTexture(int enemyType) const;
    GLuint getProjectileTexture() const;
    GLuint getShieldTexture() const;
    GLuint getFlagTexture() const;
    GLuint getVictoryTexture() const;
    void bindWallTexture() const;
    void bindGunTexture(int gunType) const;
    void bindGunFiringTexture(int gunType) const;
    void bindEnemyTexture(int enemyType) const;
    void bindDoorClosedTexture() const;
    void bindDoorOpenTexture() const;
    void bindProjectileTexture() const;
    void bindShieldTexture() const;
    void bindFlagTexture() const;
    void bindVictoryTexture() const;
    
private:
    bool loadTexture(const std::string& filename, GLuint& textureID);
    void cleanupTexture(GLuint& textureID);
};

#endif

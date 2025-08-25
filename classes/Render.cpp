#include "Render.hpp"
#include "Enemies.hpp"
#include "Gun.hpp"
#include "Texture.hpp"
#include "MapValues.hpp"
#include <GLUT/glut.h>  
#include <algorithm> 
#include <iostream>
#include <cmath>
#include <string>

render::render(int width, int height) { //constructor
    texture = nullptr;
    screenWidth = width ;
    screenHeight = height;
    zBuffer.resize(width, INFINITY);
}

render::~render() { //destructor
}

void render::setTexture(Texture* aTexture) { //point toward a texture
    texture = aTexture;
}

void render::clear() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    std::fill(zBuffer.begin(), zBuffer.end(), INFINITY); //reset the buffer
};


void render::renderFloorAndCeiling() { //render the floor and the ceiling with solid colors
    glColor3f(0.2f, 0.2f, 0.2f); // dark grey floor
    glBegin(GL_QUADS);
        glVertex2f(-1, 0);
        glVertex2f(1, 0);
        glVertex2f(1, -1);
        glVertex2f(-1, -1);
    glEnd();
    
    // Use dark red color for ceiling
    glColor3f(0.3f, 0.0f, 0.0f); // dark red ceiling
    glBegin(GL_QUADS);
        glVertex2f(-1, 1);
        glVertex2f(1, 1);
        glVertex2f(1, 0);
        glVertex2f(-1, 0);
    glEnd();
};

/*Source : https://lodev.org/cgtutor/raycasting.html#The_Basic_Idea_*/

void render::renders(const std::vector<OutputRaycasting>& Output, const player& gamePlayer) {
    renderFloorAndCeiling(); 
    glEnable(GL_TEXTURE_2D); //enable textures
    for (int x = 0; x < screenWidth; x++) { //draw walls
        const auto& ray = Output[x];
        float perpwalldist = ray.perpWallDist;
        int lineHeight = static_cast<int>(screenHeight / perpwalldist); // height of line to draw
        
        /*the texture are stretching a lot when going near them : chatGPT gave me this solution
        It does not work alot. I have also tried the create a minimum distance between walls 
        and the player*/
        int maxLineHeight = screenHeight * 3.0f;
        if (lineHeight > maxLineHeight) lineHeight = maxLineHeight;
        
        // Calculate lowest and highest pixel to fill
        int drawStart = -lineHeight / 2 + screenHeight / 2;
        int drawEnd = lineHeight / 2 + screenHeight / 2;
        
        // Calculate original draw boundaries before clamping for texture coordinates
        int originalDrawStart = drawStart;
        int originalDrawEnd = drawEnd;
        
        // Clamp to screen boundaries
        if (drawStart < 0) drawStart = 0;
        if (drawEnd >= screenHeight) drawEnd = screenHeight - 1;

        zBuffer[x] = ray.perpWallDist; //store the wall distance in the buffer

        
        if (ray.mapvalue == WALL || ray.mapvalue == DOOR) {
            if (ray.Door) {
                if (ray.DoorOpen) {
                    texture->bindDoorOpenTexture();
                } else {
                    texture->bindDoorClosedTexture();
                }
            } else {
                if (texture) {
                    texture->bindWallTexture(); //
                }
            }
        } else {
            continue;
        }
        
        float texX = ray.wallX; // texture coordinate
        float texYTop = 1.0f;
        float texYBottom = 0.0f;
        
        // If the wall extends beyond screen boundaries, calculate which part of texture to show
        if (originalDrawStart < 0 || originalDrawEnd >= screenHeight) {
            // Calculate the ratio of visible wall height to total wall height
            float totalWallHeight = originalDrawEnd - originalDrawStart;
            float visibleWallHeight = drawEnd - drawStart;
                
            if (totalWallHeight > 0) {
                // Calculate texture offsets based on clipped portions
                float topClip = (originalDrawStart < 0) ? -originalDrawStart : 0;
                float bottomClip = (originalDrawEnd >= screenHeight) ? originalDrawEnd - screenHeight + 1 : 0;
                    
                // Map clipped portions to texture coordinates
                float topTexOffset = topClip / totalWallHeight;
                float bottomTexOffset = bottomClip / totalWallHeight;
                    
                texYTop = 1.0f - topTexOffset;
                texYBottom = bottomTexOffset;
            }
        }
        float xPos = x / (float)screenWidth * 2 - 1;
        float width = 2.0f / screenWidth;
        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_QUADS);
            glTexCoord2f(texX, texYTop); glVertex2f(xPos, 2 * drawStart / (float)screenHeight - 1);
            glTexCoord2f(texX, texYTop); glVertex2f(xPos + width, 2 * drawStart / (float)screenHeight - 1);
            glTexCoord2f(texX, texYBottom); glVertex2f(xPos + width, 2 * drawEnd / (float)screenHeight - 1);
            glTexCoord2f(texX, texYBottom); glVertex2f(xPos, 2 * drawEnd / (float)screenHeight - 1);
        glEnd();
    }
    
    //render open doors encountered along rays as transparent overlays (chatGPT)
    texture->bindDoorOpenTexture();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
    for (int x = 0; x < screenWidth; x++) {
        const auto& ray = Output[x];     
        // Render all open doors encountered along this ray
        for (const auto& door : ray.openDoorsEncountered) {
            float doorDist = door.first;
            float doorWallX = door.second;     
            // Calculate height of door to draw
            int lineHeight = (int)(screenHeight / doorDist);
            int maxLineHeight = screenHeight * 1.5;
            if (lineHeight > maxLineHeight) lineHeight = maxLineHeight;     
            // Calculate draw boundaries
            int drawStart = -lineHeight / 2 + screenHeight / 2;
            int drawEnd = lineHeight / 2 + screenHeight / 2;
            // Clamp to screen boundaries
            if (drawStart < 0) drawStart = 0;
            if (drawEnd >= screenHeight) drawEnd = screenHeight - 1;
            float xPos = x / (float)screenWidth * 2 - 1;
            float width = 2.0f / screenWidth;
            // Set brightness
            float brightness = 0.95f; // Slightly dimmed for overlay effect
            glColor4f(brightness, brightness, brightness, 1.0f); // Let texture alpha control transparency
            glBegin(GL_QUADS);
            glTexCoord2f(doorWallX, 1.0f); glVertex2f(xPos, 2 * drawStart / (float)screenHeight - 1);
            glTexCoord2f(doorWallX, 1.0f); glVertex2f(xPos + width, 2 * drawStart / (float)screenHeight - 1);
            glTexCoord2f(doorWallX, 0.0f); glVertex2f(xPos + width, 2 * drawEnd / (float)screenHeight - 1);
            glTexCoord2f(doorWallX, 0.0f); glVertex2f(xPos, 2 * drawEnd / (float)screenHeight - 1);
            glEnd();
        }
    }
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}

/*source : https://github.com/naezith/wolf3d-clone/blob/master/main.cpp*/

void render::renderEnemies(const player& player, const std::vector<Enemies*>& enemies, const std::vector<float>& currentZBuffer) {
    std::vector<std::pair<float, Enemies*>> visibleEnemies;
    for (auto& enemy : enemies) { //look if enemy is visible
        float dx = enemy->x - player.posX; //distance between enemies and player
        float dy = enemy->y - player.posY;
        float distance = std::sqrt(dx*dx + dy*dy);

        float invDet = 1.0f / (player.planeX * player.dirY - player.dirX * player.planeY); //transform into camera space
        float cameraEneX = invDet * (player.dirY * dx - player.dirX * dy);
        float cameraEneY = invDet * (-player.planeY * dx + player.planeX * dy);
        
        if (cameraEneY <= 0) { //don't render behind the player
            continue;
        }
        visibleEnemies.push_back(std::make_pair(distance, enemy));
    }
    std::sort(visibleEnemies.begin(), visibleEnemies.end(), [](const std::pair<float, Enemies*>& a, const std::pair<float, Enemies*>& b) { 
            return a.first > b.first; 
        }); //sort enemies by distances such that they are rendered in the correct order
    
    glMatrixMode(GL_PROJECTION); //orthographic projection
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, screenWidth, 0, screenHeight, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glEnable(GL_BLEND); //for transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (auto& enemy : visibleEnemies) {
        const auto& theEnemies = enemy.second;
        float dx = theEnemies->x - player.posX;
        float dy = theEnemies->y - player.posY;
        float distance = enemy.first;
        float invDet = 1.0f / (player.planeX * player.dirY - player.dirX * player.planeY); //to camera space 
        float cameraEnX = invDet * (player.dirY * dx - player.dirX * dy);
        float cameraEnY = invDet * (-player.planeY * dx + player.planeX * dy);\

        if (!theEnemies->alive) { //don't render dead enemies
            continue;
        }

        float cameraEnHoriz = cameraEnX / cameraEnY; // horizontal coordinates in camera space
        int screenX = static_cast<int>(screenWidth / 2 * (1 + cameraEnHoriz)); // to screen space
        float spriteHeight = screenHeight / cameraEnY * 0.8f;  // sprite boundaries
        float spriteWidth = spriteHeight * 0.75f;
        int spriteTop = static_cast<int>((screenHeight - spriteHeight) / 2);
        int spriteLeft = screenX - static_cast<int>(spriteWidth / 2);
        
        GLuint enemyTexture = 0;
        enemyTexture = texture->getEnemyTexture(static_cast<int>(theEnemies->getType()));
        glEnable(GL_TEXTURE_2D);
        texture->bindEnemyTexture(static_cast<int>(theEnemies->getType()));
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        for (int x = spriteLeft; x < spriteLeft + spriteWidth; x++) {
            if (x >= 0 && x < screenWidth && x < currentZBuffer.size()) {
                if (cameraEnY < currentZBuffer[x]) {
                    // Calculate texture U coordinate (horizontal) - flipped for 180 degree rotation (ChatGPT)
                    float texU = 1.0f - (float)(x - spriteLeft) / spriteWidth;   
                    glBegin(GL_QUADS);
                        glTexCoord2f(texU, 1.0f); glVertex2i(x, spriteTop);
                        glTexCoord2f(texU, 1.0f); glVertex2i(x + 1, spriteTop);
                        glTexCoord2f(texU, 0.0f); glVertex2i(x + 1, spriteTop + spriteHeight);
                        glTexCoord2f(texU, 0.0f); glVertex2i(x, spriteTop + spriteHeight);
                    glEnd();
                    }
                }
            }
            glDisable(GL_TEXTURE_2D);
    }
    glDisable(GL_BLEND);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void render::renderProjectiles(const player& player, const std::vector<std::unique_ptr<Projectile>>& projectiles) {
    glMatrixMode(GL_PROJECTION); //orthographic projection
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, screenWidth, 0, screenHeight, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glEnable(GL_BLEND); //transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (const auto& projectile : projectiles) {
        float dx = projectile->x - player.posX;
        float dy = projectile->y - player.posY;
        
        float invDet = 1.0f / (player.planeX * player.dirY - player.dirX * player.planeY); //transfo to camera space
        float cameraProjX = invDet * (player.dirY * dx - player.dirX * dy);
        float cameraProjY = invDet * (-player.planeY * dx + player.planeX * dy);
        
        if (cameraProjY <= 0) { //don't render behind player
            continue;
        }
        float cameraProjHoriz = cameraProjX / cameraProjY;
        int screenX = static_cast<int>(screenWidth / 2 * (1 + cameraProjHoriz)); //to screen space
        
        int projectileSize = static_cast<int>(screenHeight / cameraProjY * 0.5f); //size of projectile when player moving
        int projectileLeft = screenX - projectileSize / 2;
        int projectileTop = screenHeight / 2 - projectileSize / 2;
        bool visible = false; //only render visible one
        for (int x = projectileLeft; x < projectileLeft + projectileSize; x++) {
            if (x >= 0 && x < screenWidth && cameraProjY < zBuffer[x]) {
                visible = true;
                break;
            }
        }
        if (visible) {
            glEnable(GL_TEXTURE_2D);
            texture->bindProjectileTexture();
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);  
            glBegin(GL_QUADS);
                glTexCoord2f(1.0f, 1.0f); glVertex2i(projectileLeft, projectileTop);
                glTexCoord2f(0.0f, 1.0f); glVertex2i(projectileLeft + projectileSize, projectileTop);
                glTexCoord2f(0.0f, 0.0f); glVertex2i(projectileLeft + projectileSize, projectileTop + projectileSize);
                glTexCoord2f(1.0f, 0.0f); glVertex2i(projectileLeft, projectileTop + projectileSize);
            glEnd();  
            glDisable(GL_TEXTURE_2D);     
        }
    }
    glDisable(GL_BLEND);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void render::renderGun(const player& player, float deltaTime, bool isFiring) {
    Gun* currentGun = player.getCurrentGun();
    glMatrixMode(GL_PROJECTION); //orthographic projection
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);   
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity(); 
    GLuint gunTexture = texture->getGunTexture(static_cast<int>(currentGun->getType()));
    GLuint gunFiringTexture =  texture->getGunFiringTexture(static_cast<int>(currentGun->getType()));
    glEnable(GL_TEXTURE_2D);
    if (isFiring) { //different texture if firing or not
        texture->bindGunFiringTexture(static_cast<int>(currentGun->getType()));
    } else {
        texture->bindGunTexture(static_cast<int>(currentGun->getType()));
    }
    glEnable(GL_BLEND); //transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(-0.5f, -1.2f);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(0.5f, -1.2f);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(0.5f, -0.2f);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(-0.5f, -0.2f);
    glEnd();
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    
}

void render::renderShield() {
    GLuint shieldTexture = texture->getShieldTexture();
    glMatrixMode(GL_PROJECTION); //orthographic projection
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glEnable(GL_TEXTURE_2D); //enable and bind texture
    texture->bindShieldTexture();
    glEnable(GL_BLEND); //blending for transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS); //draw shield
        glTexCoord2f(1.0f, 1.0f); glVertex2f(-0.5f, -1.2f);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(0.5f, -1.2f);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(0.5f, -0.2f);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(-0.5f, -0.2f);
    glEnd();
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void render::renderCheckpointFlags(const player& player, const std::vector<std::pair<int, int>>& checkpointPositions) {
    std::vector<std::pair<float, std::pair<int, int>>> visibleFlags; // look for visible flag
    for (const auto& checkpoint : checkpointPositions) {
        float flagX = checkpoint.first;
        float flagY = checkpoint.second;
        float dx = flagX - player.posX;
        float dy = flagY - player.posY;
        float distance = std::sqrt(dx*dx + dy*dy);

        visibleFlags.push_back(std::make_pair(distance, checkpoint));
    }
    glEnable(GL_BLEND); //enable blending for transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GLuint flagTexture = texture->getFlagTexture();;
    for (const auto& flagData : visibleFlags) {
        float distance = flagData.first;
        const auto& checkpoint = flagData.second;
        float flagX = checkpoint.first; //position in map space
        float flagY = checkpoint.second;
        float dx = flagX - player.posX;
        float dy = flagY - player.posY;
        
        float invDet = 1.0f / (player.planeX * player.dirY - player.dirX * player.planeY); //transform into camera space
        float cameraFlagX = invDet * (player.dirY * dx - player.dirX * dy);
        float cameraFlagY = invDet * (-player.planeY * dx + player.planeX * dy);
        
        if (cameraFlagY <= 0) { // do not render flags behind the player
            continue; 
        }

        float cameraFlagHoriz = cameraFlagX / cameraFlagY; // horizontal coordinates in camera space
        int screenFlagX = static_cast<int>(screenWidth / 2 * (1 + cameraFlagHoriz)); // coordinate in screen space
        
        if (screenFlagX >= 0 && screenFlagX < screenWidth) {
            if (distance < zBuffer[screenFlagX]) {
                /*Change the size of the flag wrt the distance to the player*/
                float flagHeight = screenHeight / cameraFlagY;
                float flagWidth = flagHeight * 0.8f;
                
                glMatrixMode(GL_PROJECTION); //orthographic projection for 2D render on 3D world
                glPushMatrix();
                glLoadIdentity();
                glOrtho(0, screenWidth, 0, screenHeight, -1, 1);
                glMatrixMode(GL_MODELVIEW);
                glPushMatrix();
                glLoadIdentity();
                glEnable(GL_TEXTURE_2D); //enable and bind texture
                texture -> bindFlagTexture();
                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                glBegin(GL_QUADS);
                    glTexCoord2f(0.0f, 1.0f); glVertex2i(screenFlagX - flagWidth / 2, (screenHeight / 2) - flagHeight / 2);
                    glTexCoord2f(1.0f, 1.0f); glVertex2i(screenFlagX + flagWidth / 2, (screenHeight / 2) - flagHeight / 2);
                    glTexCoord2f(1.0f, 0.0f); glVertex2i(screenFlagX + flagWidth / 2, (screenHeight / 2) + flagHeight / 2);
                    glTexCoord2f(0.0f, 0.0f); glVertex2i(screenFlagX - flagWidth / 2, (screenHeight / 2) + flagHeight / 2);
                glEnd(); 
                glDisable(GL_TEXTURE_2D);
            }
            glMatrixMode(GL_PROJECTION);
            glPopMatrix();
            glMatrixMode(GL_MODELVIEW);
            glPopMatrix();
        }
    }
    glDisable(GL_BLEND);
}

void render::renderVictoryFlag(const player& player, const Map& worldMap) {
    std::vector<std::pair<int, int>> victoryPositions; //find the victory flag
    int mapWidth = worldMap.getWidth();
    int mapHeight = worldMap.getHeight();
    for (int y = 0; y < mapHeight; ++y) {
        for (int x = 0; x < mapWidth; ++x) {
            if (worldMap.getvalue(x, y) == VICTORY) {
                victoryPositions.push_back({x, y});
            }
        }
    }
    std::vector<std::pair<float, std::pair<int, int>>> visibleFlags; //look for visible victoryflags
    for (const auto& pos : victoryPositions) {
        float flagX = pos.first; 
        float flagY = pos.second; 
        float dx = flagX - player.posX;
        float dy = flagY - player.posY;
        float distance = std::sqrt(dx*dx + dy*dy);
        bool isVisible = true; 
        float stepSize = 0.1f;
        int steps = static_cast<int>(distance / stepSize);
        for (int i = 1; i < steps; ++i) { //follow a ray from the player towards the Victory
            float t = static_cast<float>(i) / steps;
            float checkX = player.posX + t * dx;
            float checkY = player.posY + t * dy;
            int mapX = static_cast<int>(checkX);
            int mapY = static_cast<int>(checkY);
            if (mapX >= 0 && mapX < mapWidth && mapY >= 0 && mapY < mapHeight) { //look if we encounter a wall
                int mapValue = worldMap.getvalue(mapX, mapY);
                if (mapValue == WALL) { 
                    isVisible = false;
                    break;
                }
            }
        }
        
        if (isVisible) {
            visibleFlags.push_back(std::make_pair(distance, pos));
        }
    }

    glEnable(GL_BLEND); //enable blending for transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GLuint victoryTexture = texture->getVictoryTexture();
    for (const auto& flagData : visibleFlags) {
        float distance = flagData.first;
        const auto& pos = flagData.second;
        float flagX = pos.first; //position in map space
        float flagY = pos.second;
        float dx = flagX - player.posX;
        float dy = flagY - player.posY;
        
        float invDet = 1.0f / (player.planeX * player.dirY - player.dirX * player.planeY); //transform coord in camera space
        float cameraFlagX = invDet * (player.dirY * dx - player.dirX * dy);
        float cameraFlagY = invDet * (-player.planeY * dx + player.planeX * dy);
        
        if (cameraFlagY <= 0) { // do not render flags behind the player
            continue; 
        }
 
        float cameraFlagHoriz = cameraFlagX / cameraFlagY; // horizontal coordinates in camera space
        int screenFlagX = static_cast<int>(screenWidth / 2 * (1 + cameraFlagHoriz)); //coordinate in screen space
        
        if (screenFlagX >= 0 && screenFlagX < screenWidth) {
            if (distance < zBuffer[screenFlagX]) {
                /*Change the size of the flag wrt the distance to the player*/
                float flagHeight = screenHeight / cameraFlagY;
                float flagWidth = flagHeight * 0.8f;
                
                glMatrixMode(GL_PROJECTION); //orthographic projection for 2D render on 3D world
                glPushMatrix();
                glLoadIdentity();
                glOrtho(0, screenWidth, 0, screenHeight, -1, 1);
                glMatrixMode(GL_MODELVIEW);
                glPushMatrix();
                glLoadIdentity();
                glEnable(GL_TEXTURE_2D); // enable and bind textures 
                texture -> bindVictoryTexture();
                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);   
                glBegin(GL_QUADS);
                    glTexCoord2f(0.0f, 1.0f); glVertex2i(screenFlagX - flagWidth / 2, (screenHeight / 2) - flagHeight / 2);
                    glTexCoord2f(1.0f, 1.0f); glVertex2i(screenFlagX + flagWidth / 2, (screenHeight / 2) - flagHeight / 2);
                    glTexCoord2f(1.0f, 0.0f); glVertex2i(screenFlagX + flagWidth / 2, (screenHeight / 2) + flagHeight / 2);
                    glTexCoord2f(0.0f, 0.0f); glVertex2i(screenFlagX - flagWidth / 2, (screenHeight / 2) + flagHeight / 2);
                glEnd();               
                glDisable(GL_TEXTURE_2D);
            }
            glMatrixMode(GL_PROJECTION);
            glPopMatrix();
            glMatrixMode(GL_MODELVIEW);
            glPopMatrix();
        }
    }
    glDisable(GL_BLEND);
}

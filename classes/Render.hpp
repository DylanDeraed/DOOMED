#ifndef RENDER_HPP
#define RENDER_HPP
#include"Raycasting.hpp"
#include"Player.hpp"
#include"Enemies.hpp"
#include"Gun.hpp"
#include"Projectile.hpp"
#include"Texture.hpp"
#include<vector>


class render{
    private:
        int screenWidth;
        int screenHeight;
        Texture* texture; //pointer to texture class
    public:
        render(int width, int height); //constructor
        ~render(); //destructor
        std::vector<float> zBuffer; //store wall distances
        void setTexture(Texture* aTexture);
        void renders(const std::vector<OutputRaycasting>& Output, const player& gamePlayer); //render function from the result of raycasting 
        void renderFloorAndCeiling(); //render the floor and the ceiling with player movement
        void renderEnemies(const player& player, const std::vector<Enemies*>& enemies, const std::vector<float>& currentZBuffer); //render the enemies
        void renderProjectiles(const player& player, const std::vector<std::unique_ptr<Projectile>>& projectiles); //render enemy projectiles
        void renderGun(const player& player, float deltaTime, bool firing = false); // Render the gun
        void renderShield(); // Render the shield during parry
        void renderCheckpointFlags(const player& player, const std::vector<std::pair<int, int>>& checkpointPositions); // Render checkpoint flags
        void renderVictoryFlag(const player& player, const Map& worldMap);
        void clear();
};

#endif
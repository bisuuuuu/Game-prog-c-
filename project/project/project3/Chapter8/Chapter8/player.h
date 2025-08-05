#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;
class player{
private:
float START_SPEED=200;
float START_HEALTH=100;
Vector2f m_Position;
Vector2f m_Resolution;
Sprite m_Sprite;
Texture m_Texture;
IntRect m_Arena;
int m_TileSize;
bool m_UpPressed;
bool m_DownPressed;
bool m_LeftPressed;
bool m_RightPressed;
int m_Health;
int m_MaxHealth;
int m_LastHit;
float m_Speed;
};

public:
Player();
void spawn(IntRect arena,int tilesize,vector2f resolution);
void resetPlayerStats();
bool hit(Time timeHit);
Time getLastHitTime();
FloatRect getPosition();
Vector2f getCenter();
float getRotation();
Sprite getSprite();

void moveLeft();
void moveRight();
void moveUp();
void moveDown();

void stopLeft();
void stopeRight();
void stopUp();
void stopDown();

void update(float elapsedTime,Vector2i mousePosition);

void upgradeSpeed();
void upgradeHealth();
void increaseHealthLevel(int amount);
int getHealth();

#pragma once

#include <raymath.h>
#include <iostream>
using namespace std;

#include "SceneObject.h"
#include "SpriteObject.h"
#include "Matrix3.h"
#include "Collision.h"


class Game_01{
public:
    Game_01();
    ~Game_01();


    float Speed = 100.0f;
    float Scale_Multi = 2.0f;    // scale multiplier 
    bool Scale_Active = false;  // scale switch

    SceneObject* tankObject = new SceneObject();
    SpriteObject* tankSprite = new SpriteObject();

    SceneObject* turretObject = new SceneObject();
    SpriteObject* turretSprite = new SpriteObject();

    Collision* collisionObject = new Collision(450, 250, 100, 100);

    vector<SpriteObject*> bullets;
    void AddBullet(SpriteObject* bullet);

    void Init();
    void Shutdown();
    void Update();
    void Draw();

private:
    double currentTime = 0;
    double lastTime = 0;
    float deltaTime = 0.005f;
    float timer = 0;
    int fps = 1;
    int frames = 0;
    float m_timer = 0.005f;

    float m_last = 0;
    float fireRate = 0.15;

};


#include "Game_01.h"

Game_01::Game_01(){
}

Game_01::~Game_01(){
	delete turretObject;
	turretObject = nullptr;
	delete tankObject;
	tankObject = nullptr;
	delete tankSprite;
	tankSprite = nullptr;
	delete turretSprite;
	turretSprite = nullptr;
	delete collisionObject;
	collisionObject = nullptr;

	for (int i = 0; i < bullets.size(); i++) {
		bullets.erase(bullets.begin() + i);
		i--;
	}
}

void Game_01::AddBullet(SpriteObject* bullet){
	if (bullet != nullptr) {
		bullet->Load("../Images/bulletRed1.png");
		bullet->localTransform = turretObject->globalTransform;

		// offset spawn location to end of turret
		MathClasses::Vector3 facing(bullet->localTransform.m4, bullet->localTransform.m5, 0);
		facing *= deltaTime * Speed * 33;
		bullet->localTransform.Translate(facing.x, facing.y, 0);
		bullets.push_back(bullet);
	}
}

void Game_01::Init(){

	SetTargetFPS(60);
	tankSprite->Load("../Images/tankBody_blue_outline.png");
	turretSprite->Load("../Images/tankBlue_barrel1_outline.png");

	// set up the scene object hierarchy - parent the turret to the base, 
	// then the base to the tank sceneObject
	turretObject->AddChild(turretSprite); 
	tankObject->AddChild(tankSprite); 
	tankObject->AddChild(turretObject); 

	// set sprite rotation offset
	//tankSprite->Rotate(PI / 2.f);				 // why no work? - not need anymore
	//turretSprite->Rotate(PI / 2.f);			 // why no work? - not need anymore

	// set offset translations
	tankObject->localTransform.Translate(320, 200, 0); 
	tankSprite->localTransform.Translate(-tankSprite->Width / 2.f, -tankSprite->Height / 2.f, 0);
	turretSprite->localTransform.Translate(-turretSprite->Width / 2.f, 0, 0);

}

void Game_01::Shutdown(){
}

void Game_01::Update(){
	// update timer 
	lastTime = currentTime;
	currentTime = GetTime(); 
	deltaTime = (currentTime - lastTime);
	timer += deltaTime;
	if (timer >= 1) {
		fps = frames;
		frames = 0;
		timer -= 1;
	}
	frames++;
	m_timer += deltaTime;

	// detect keyboard input
	if (IsKeyDown(KEY_A)) tankObject->Rotate(deltaTime);	
	if (IsKeyDown(KEY_D)) tankObject->Rotate(-deltaTime);		 
	if (IsKeyDown(KEY_W)) {
		MathClasses::Vector3 facing(tankObject->localTransform.m4, tankObject->localTransform.m5, 0);
		facing *= deltaTime * Speed;
		tankObject->localTransform.Translate(facing.x, facing.y, 0);
	}
	if (IsKeyDown(KEY_S)) {
		MathClasses::Vector3 facing(tankObject->localTransform.m4, tankObject->localTransform.m5, 0);
		facing *= deltaTime * -Speed;
		tankObject->localTransform.Translate(facing.x, facing.y, 0);
	}
	if (IsKeyDown(KEY_Q)) turretObject->localTransform.RotateZ(1.f / GetFPS());	 
	if (IsKeyDown(KEY_E)) turretObject->localTransform.RotateZ(-deltaTime);		 
	if (IsKeyDown(KEY_SPACE)) {
		if (m_timer - m_last >= fireRate) { 
			AddBullet(new SpriteObject);
			m_last = m_timer;
		}
	}

	tankObject->Update(); 

	if (bullets.size() > 0) {
		// move bullets
		for (int i = 0; i < bullets.size(); i++) {
			MathClasses::Vector3 facing(bullets[i]->localTransform.m4, bullets[i]->localTransform.m5, 0);
			facing *= deltaTime * Speed * 10; 
			bullets[i]->localTransform.Translate(facing.x, facing.y, 0);
			bullets[i]->Update();
			// delete bullet if off screen - make it collision based
			if (bullets[i]->globalTransform.m7 >= 640 || bullets[i]->globalTransform.m7 <= 0 ||
				bullets[i]->globalTransform.m8 >= 400 || bullets[i]->globalTransform.m8 <= 0 || // edge of screen
				collisionObject->Overlaps(bullets[i])) {
				bullets.erase(bullets.begin() + i);
				i--;
			}
		}
	}
}

void Game_01::Draw(){

	if (bullets.size() > 0) {
		for (int i = 0; i < bullets.size(); i++) {
			bullets[i]->Draw();
		}
	}
	collisionObject->Draw();
	tankObject->Draw();
	DrawText(TextFormat("FPS: %d", fps), 10, 10, 25, GREEN); // can also get fps from GetFPS() - raylib
}

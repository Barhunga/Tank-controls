#include "SpriteObject.h"


SpriteObject::SpriteObject(){
}

SpriteObject::~SpriteObject(){
}


void SpriteObject::Draw(){
	Vector2 temp;
	temp.x = globalTransform.m7;
	temp.y = globalTransform.m8;
	DrawTextureEx(texture, temp, GetRotation() * (float)(180.0f / PI), 1, WHITE);
}

void SpriteObject::Load(const char* filename){
	image = LoadImage(filename);
	texture = LoadTextureFromImage(image);
	UnloadImage(image);
	Width = texture.width;
	Height = texture.height;
}

float SpriteObject::GetRotation() {
	return (float)atan2(globalTransform.m2, globalTransform.m1);
}

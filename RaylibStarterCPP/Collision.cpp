#include "Collision.h"

Collision::Collision()
{
	pos.x = 0;
	pos.y = 0;
	pos.z = 1;
}

Collision::Collision(float x, float y, float width, float height)
{
	pos.x = x;
	pos.y = y;
	pos.z = 1;
	Width = width;
	Height = height; 
}

Collision::~Collision()
{
}

void Collision::Draw()
{
	DrawRectangle(pos.x, pos.y, Width, Height, YELLOW); 
}

bool Collision::Overlaps(SpriteObject* sprite)
{
	// test for not overlapped as it exits faster
	return !(pos.x + Width < sprite->globalTransform.m7 || pos.y + Height < sprite->globalTransform.m8 ||
		pos.x > sprite->globalTransform.m7 || pos.y > sprite->globalTransform.m8);
}

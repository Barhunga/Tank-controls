#pragma once

#include <raymath.h>
#include "SpriteObject.h"
#include "Vector3.h"

class Collision
{
public:
	Collision();
	Collision(float x, float y, float width, float height);
	~Collision();
	
	MathClasses::Vector3 pos;

	void Draw();
	bool Overlaps(SpriteObject* sprite);

	float Width = 10;
	float Height = 10;
};


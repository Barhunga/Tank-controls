#pragma once

#include <raymath.h>
#include <iostream>
using namespace std;

#include "SceneObject.h"
#include "Matrix3.h"

class SpriteObject : public SceneObject {
public:
	SpriteObject();
	~SpriteObject();

	// vars
	Texture2D texture = Texture2D();
	Image image = Image();

	int def_Width = 0;
	int def_Height = 0;

	float Width = 0;
	float Height = 0;

	void Draw() override;

	void Load(const char* filename);

	float GetRotation();

};


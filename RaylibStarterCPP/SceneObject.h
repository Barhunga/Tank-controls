#pragma once

#include <raymath.h>
#include <iostream>
#include <vector>
using namespace std;

#include "Matrix3.h"
using namespace MathClasses;

class SceneObject{
public:	
	SceneObject();
	~SceneObject();

	SceneObject* parent = nullptr;
	vector<SceneObject*> children;

	Matrix3 localTransform;
	Matrix3 globalTransform;

	void Update();
	virtual void Draw();
	void Rotate(float radians);

	SceneObject* GetChild(int index);
	int GetChildCount();
	void AddChild(SceneObject* child); 
	void RemoveChild(SceneObject* child); 
};


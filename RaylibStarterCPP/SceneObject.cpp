#include "SceneObject.h"

SceneObject::SceneObject(){
	localTransform = Matrix3::MakeIdentity();
}

SceneObject::~SceneObject(){
	// remove parent
	if (parent != nullptr) {
		//parent->RemoveChild(this);
		//delete parent;
		parent = nullptr;
	}

	// remove children
	for (int i = 0; i < GetChildCount(); i++) {
	//	delete children[i];
		children[i] = nullptr;
	}
	children.clear();
}

void SceneObject::Update(){
	// update transform
	if (parent != nullptr) globalTransform = parent->globalTransform * localTransform;
	else globalTransform = localTransform;

	// update children
	for (int i = 0; i < GetChildCount(); i++) { 
		GetChild(i)->Update(); 
	}
}

void SceneObject::Draw(){
	
	// draw children
	for (int i = 0; i < GetChildCount(); i++) {
		GetChild(i)->Draw();
	}
}

void SceneObject::Rotate(float radians){
	localTransform.RotateZ(radians);
	Update();
}

SceneObject* SceneObject::GetChild(int index){
	return children[index];
}

int SceneObject::GetChildCount(){
	return children.size();
}


void SceneObject::AddChild(SceneObject* child){
	if (child != nullptr) {
		child->parent = this; // assign this object as parent
		children.push_back(child); // add new child to children vector
		cout << " -- SceneObject set in children vector-- " << endl;
	}
}

void SceneObject::RemoveChild(SceneObject* child){
	if (child != nullptr) {
		//delete child->parent;
		child->parent = nullptr; // assign parent to nullptr
		cout << " -- SceneObject removed from children vector-- " << endl;
	}
}

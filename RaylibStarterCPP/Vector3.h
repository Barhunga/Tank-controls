#pragma once
#include <iostream>
#include <string>
using namespace std;

namespace MathClasses
{
	class Vector3
	{
	public:
		Vector3();
		Vector3(float value_x, float value_y, float value_z);
		~Vector3();
	public:
		float Dot(Vector3& other);
		Vector3 Cross(Vector3& other);
		float Magnitude();
		void Normalise();
		Vector3 Normalised();
		float Angle(Vector3 target, Vector3 facing_direction);
		float Distance(Vector3 target);
	public:
		Vector3 operator+(Vector3 other);
		Vector3& operator+=(Vector3 other);
		Vector3 operator-(Vector3 other);
		Vector3& operator-=(Vector3 other);
		Vector3 operator*(float value);
		Vector3& operator*=(float value);
		friend Vector3 operator*(float a, Vector3 b);
		Vector3 operator/(float value);
		Vector3& operator/=(float value);
		bool operator==(Vector3 other) const;
		bool operator!=(Vector3 other);
		float& operator[](int i);
		const float& operator[](int i) const;
		//operator float*();
		string ToString() const;
		friend ostream& operator<<(ostream& os, Vector3 b);
	public:
		float x, y, z;
	};

}
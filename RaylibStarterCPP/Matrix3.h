#pragma once
#include <string>
#include "Vector3.h"
using namespace std;
namespace MathClasses
{
	class Matrix3
	{
	public:
		Matrix3();
		Matrix3(float q, float w, float e, float r, float t, float y, float u, float i, float o);
		Matrix3(float input[]); 
		~Matrix3();
	public:
		static Matrix3 MakeIdentity();
		Matrix3 Transposed();
		static Matrix3 MakeTranslation(float a, float b, float c);
		static Matrix3 MakeTranslation(Vector3 a);
		void Translate(float x, float y, float z);
		static Matrix3 MakeRotateX(float a);
		static Matrix3 MakeRotateY(float a);
		static Matrix3 MakeRotateZ(float a);
		void RotateX(float a);
		void RotateY(float a);
		void RotateZ(float a);
		static Matrix3 MakeEuler(float pitch, float yaw, float roll); 
		static Matrix3 MakeEuler(Vector3 a);
		static Matrix3 MakeScale(float a, float b);
		static Matrix3 MakeScale(float a, float b, float c);
		static Matrix3 MakeScale(Vector3 a);
		void setScaled(float a, float b, float c);
	public:
		Vector3 operator*(Vector3 other);
		Matrix3 operator*(Matrix3 other);
		float& operator[](int i);
		bool operator==(Matrix3 other) const;
		string ToString() const; 
		friend ostream& operator<<(ostream& os, Matrix3 b);
	public:
		union
		{
			// as individual floats
			struct
			{
				float m1, m2, m3, m4, m5, m6, m7, m8, m9;
			};
			// as a 1-D array
			float v[9];
			// as a 2-D array
			float mm[3][3];
			// as Vector3s
			Vector3 axis[3];
		};
	};
}
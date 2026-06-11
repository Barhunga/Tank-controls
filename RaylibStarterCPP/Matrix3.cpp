#include "Matrix3.h"

MathClasses::Matrix3::Matrix3()
{
	for (int i = 0; i < 9; i++) {
		v[i] = 0;
	}
}

MathClasses::Matrix3::Matrix3(float q, float w, float e, float r, float t, float y, float u, float i, float o)
{
	m1 = q;
	m2 = w;
	m3 = e;
	m4 = r;
	m5 = t;
	m6 = y;
	m7 = u;
	m8 = i;
	m9 = o;
}

MathClasses::Matrix3::Matrix3(float input[])
{
	for (int i = 0; i < 9; i++) {
		v[i] = input[i];
	}
}

MathClasses::Matrix3::~Matrix3()
{
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeIdentity()
{
	Matrix3 identity;
	for (int i = 0; i < 9; i++) {
		if (i == 0 || i == 4 || i == 8) {
			identity.v[i] = 1;
		}
		else identity.v[i] = 0;
	}
	return identity; 
}

MathClasses::Matrix3 MathClasses::Matrix3::Transposed()
{
	return Matrix3(m1, m4, m7, m2, m5, m8, m3, m6, m9); 
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeTranslation(float a, float b, float c)
{
	return Matrix3(1, 0, 0,
				0, 1, 0,
				a, b, c); 
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeTranslation(Vector3 a)
{
	return Matrix3(1, 0, 0,
				0, 1, 0,
				a.x, a.y, a.z);
}

void MathClasses::Matrix3::Translate(float x, float y, float z)		
{																						
	axis[2] += Vector3(x, y, z);																													
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeRotateX(float a)
{
	return Matrix3(1, 0, 0,
				0, cosf(a), sinf(a),
				0, -sinf(a), cosf(a));
}
MathClasses::Matrix3 MathClasses::Matrix3::MakeRotateY(float a)
{
	return Matrix3(cos(a), 0, sin(a),
					0, 1, 0,
					-sin(a), 0, cos(a)); 
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeRotateZ(float a)
{
	return Matrix3(cos(a), -sin(a), 0,
					sin(a), cos(a), 0,
					0, 0, 1);
}

void MathClasses::Matrix3::RotateX(float a)								
{																			
	*this = *this * Matrix3::MakeRotateX(a);																									//
}																			
																			
void MathClasses::Matrix3::RotateY(float a)								
{																			
	*this = *this * Matrix3::MakeRotateY(a);																										//
}																			
																			
void MathClasses::Matrix3::RotateZ(float a)								
{																			
	*this = *this * Matrix3::MakeRotateZ(a);																									//
}																			

MathClasses::Matrix3 MathClasses::Matrix3::MakeEuler(float pitch, float yaw, float roll)
{
	Matrix3 x = MakeRotateX(pitch);		  
	Matrix3 y = MakeRotateY(yaw);		  
	Matrix3 z = MakeRotateZ(roll);		  
	// combine rotations in a specific order
	return (z * y * x);
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeEuler(Vector3 a)
{
	return MakeEuler(a.x, a.y, a.z);
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeScale(float a, float b)
{
	return MakeScale(a, b, 1);
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeScale(float a, float b, float c)
{
	Matrix3 scale;
	for (int i = 0; i < 9; i++) {
		if (!(i == 0) && !(i == 4) && !(i == 8)) {				
			scale.v[i] = 0;								
		}																		
	}	
	scale.v[0] = a; 
	scale.v[4] = b;
	scale.v[8] = c;
	return scale;										
}

MathClasses::Matrix3 MathClasses::Matrix3::MakeScale(Vector3 a)
{
	return MakeScale(a.x, a.y, a.z); 
}

void MathClasses::Matrix3::setScaled(float a, float b, float c)
{
	*this = *this * Matrix3::MakeScale(a, b, c);	 										
}


MathClasses::Vector3 MathClasses::Matrix3::operator*(Vector3 other)
{
	Vector3 result;
	for (int i = 0; i < 3; i++) {
		Vector3 row(mm[0][i], mm[1][i], mm[2][i]);
		result[i] = row.Dot(other);
	}
	return result;
}

MathClasses::Matrix3 MathClasses::Matrix3::operator*(Matrix3 other)
{
	Matrix3 result;
	for (int i = 0; i < 3; i++) {
		Vector3 row(mm[0][i], mm[1][i], mm[2][i]);
		for (int j = 0; j < 3; j++) {
			result.mm[j][i] = row.Dot(other.axis[j]);
		}
	}
	return result;
}

float& MathClasses::Matrix3::operator[](int i)
{
	return v[i];
}

bool MathClasses::Matrix3::operator==(Matrix3 other) const
{
	const float TOLERANCE = 0.001f;
	for (int i = 0; i < 9; i++) {
		if (abs(v[i] - other.v[i]) > TOLERANCE) return false;
	}
	return true;
}

string MathClasses::Matrix3::ToString() const
{
	string str = to_string(v[0]);
	for (int i = 1; i < 9; i++)
	{
		str += ", " + to_string(v[i]);
	}
	return str; 
}

ostream& MathClasses::operator<<(ostream& os, Matrix3 b)
{
	printf("%f, %f, %f\n%f, %f, %f\n%f, %f, %f", b.v[0], b.v[1], b.v[2], b.v[3], b.v[4], b.v[5], b.v[6], b.v[7], b.v[8]);
	return os;
}

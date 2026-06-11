#include "Vector3.h"

MathClasses::Vector3::Vector3()
{
	x = 0;
	y = 0;
	z = 0;
}

MathClasses::Vector3::Vector3(float value_x, float value_y, float value_z)
{
	x = value_x;
	y = value_y;
	z = value_z;
}

MathClasses::Vector3::~Vector3()
{
}

float MathClasses::Vector3::Dot(Vector3& other)
{
	return x * other.x + y * other.y + z * other.z;
}

MathClasses::Vector3 MathClasses::Vector3::Cross(Vector3& other)
{
	return Vector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
}

float MathClasses::Vector3::Magnitude()
{
	return sqrtf(pow(x, 2) + pow(y, 2) + pow(z, 2));
}

void MathClasses::Vector3::Normalise()
{
	float temp = Magnitude();
	if (temp != 0) {
		x /= temp;
		y /= temp;
		z /= temp;
	}
}

MathClasses::Vector3 MathClasses::Vector3::Normalised()
{
	Vector3 result(x, y, z);
	result.Normalise();
	return result;
}

float MathClasses::Vector3::Angle(Vector3 target, Vector3 facing_direction)
{
	Vector3 difference;
	difference = target - *this;
	difference.Normalise();
	float angle = acos(facing_direction.Dot(difference) / (facing_direction.Magnitude() * difference.Magnitude())) * 180 / acos(-1);
	if (facing_direction.Cross(difference).z < 0) {  // need to adjust for axis
		angle = 360 - angle;
	}
	return angle;
}

float MathClasses::Vector3::Distance(Vector3 target)
{
	Vector3 difference;
	difference = target - *this;
	return difference.Magnitude();
}

MathClasses::Vector3 MathClasses::Vector3::operator+(Vector3 other)
{
	return Vector3(x + other.x, y + other.y, z + other.z); 
}

MathClasses::Vector3& MathClasses::Vector3::operator+=(Vector3 other)
{
	x += other.x;
	y += other.y;
	z += other.z;
	return *this;
}

MathClasses::Vector3 MathClasses::Vector3::operator-(Vector3 other)
{
	return Vector3(x - other.x, y - other.y, z - other.z); 
}

MathClasses::Vector3& MathClasses::Vector3::operator-=(Vector3 other)
{
	x -= other.x;
	y -= other.y;
	z -= other.z;
	return *this;
}

MathClasses::Vector3 MathClasses::Vector3::operator*(float value)
{
	return Vector3(x * value, y * value, z * value); 
}

MathClasses::Vector3& MathClasses::Vector3::operator*=(float value)
{
	x *= value;
	y *= value;
	z *= value;
	return *this;
}

MathClasses::Vector3 MathClasses::operator*(float value, Vector3 b)
{
	return MathClasses::Vector3(b.x * value, b.y * value, b.z * value);
}

MathClasses::Vector3 MathClasses::Vector3::operator/(float value)
{
	return Vector3(x / value, y / value, z / value); 
}

MathClasses::Vector3& MathClasses::Vector3::operator/=(float value)
{
	x /= value;
	y /= value;
	z /= value;
	return *this;
}

bool MathClasses::Vector3::operator==(Vector3 other) const
{
	const float tolerance = 0.001f;
	if (abs(x - other.x) < tolerance &&
		abs(y - other.y) < tolerance &&
		abs(z - other.z) < tolerance) return true;
	return false;
}

bool MathClasses::Vector3::operator!=(Vector3 other)
{
	if (*this == other) return false;
	return true;
}

float& MathClasses::Vector3::operator[](int i)
{
	if (i == 0) return x;
	if (i == 1) return y;
	if (i == 2) return z;
}

const float& MathClasses::Vector3::operator[](int i) const
{
	if (i == 0) return x;
	if (i == 1) return y;
	if (i == 2) return z;
}

//MathClasses::Vector3::operator float* ()
//{
//	float array[3]{ x, y, z };
//	return array;
//}

string MathClasses::Vector3::ToString() const
{
	string str = to_string(x);
		str += ", " + to_string(y); 
		str += ", " + to_string(z);
	return str;
}

ostream& MathClasses::operator<<(ostream& os, Vector3 b)
{
	os << "X: " << b.x << "   Y: " << b.y << "   Z: " << b.z;
	return os;
}

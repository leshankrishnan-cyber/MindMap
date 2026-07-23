#include "../headerfiles/vecOper.h"


 

float mag(Vector2 v)
{
	return sqrt(v.x * v.x + v.y * v.y);
}

Vector2 norm(Vector2 V)
{
    float m = mag(V);
    return V / m;
}




float mag(Vector3 v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vector3 norm(Vector3 V)
{
    float m = mag(V);
    if (m == 0)return { 0,0,0 };
    return V / m;
}

Vector3 cross(Vector3 a, Vector3 b)
{
    Vector3  ans = {
        a.y*b.z-a.z*b.y,
        a.z*b.x-a.x*b.z,
        a.x*b.y-a.y*b.x};

    return ans;
}

void clamp(float* value, float min, float max)
{
	if (*value < min) *value = min;
	if (*value > max) *value = max;
}

void wrap(float* value, float min, float max)
{
	if (*value < min) *value = max;
	if (*value > max) *value = min;
}

void toggle(bool* value)
{
    if (*value) *value = false;
    else *value = true;
}
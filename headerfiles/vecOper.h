#pragma once


//useless file , update code to remove this completely and use raymath instead
#include "raylib.h"
#include "raymath.h"
#include <cmath>

float mag(Vector2 v);
Vector2 norm(Vector2 V);

float mag(Vector3 v);
Vector3 norm(Vector3 V);

Vector3 cross(Vector3 a, Vector3 b);

void clamp(float* value, float min, float max);
void wrap(float* value, float min, float max);
void toggle(bool* value);
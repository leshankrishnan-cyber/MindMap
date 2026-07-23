#pragma once

#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <algorithm>
#include <cmath>
#include "globals.h"

class Boundary {

public:

	std::vector<Vector2> points;
	float thickness;

	//quite very self explanatory
	void draw(Vector2 position);
	void drawDotted(Vector2 position, float q, float r);

	//constructors
	Boundary(std::vector<Vector2> pts, float thick);
	Boundary() : points(), thickness(1.0f) {}

};




std::vector<Vector2> genCutOffPolyBoundary(int sides, float radius,float angle, float cutoff);



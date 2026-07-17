#pragma	once

#include "raylib.h"
#include <vector>
#include "../headerfiles/vecOper.h"

#include "../headerfiles/globals.h"


std::vector<Vector2> genPolygon(int sides, float radius,float rotation);
Mesh GenPolygonPrismMesh(int sides, float radius, float height);
Vector3 screenPointToPlane(Vector2 screenPoint);

void drawOrientationAxes(Vector3 position, float size);
void allowDebugChange(float* value , float change,const char* label);
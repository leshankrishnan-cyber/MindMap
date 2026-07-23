#pragma	once

#include "raylib.h"
#include <vector>
#include <string>
#include "../headerfiles/vecOper.h"
#include "../headerfiles/globals.h"

//gen
std::vector<Vector2> genPolygon(int sides, float radius,float rotation);
Mesh GenPolygonPrismMesh(int sides, float radius, float height);

//conversions
Vector3 screenPointToPlane(Vector2 screenPoint);
Color HexToColor(unsigned int rgba);
Vector3 ColorToVec3(Color c);
std::string buildDropdownString(std::vector<std::string>& saves);

//draw
void drawOrientationAxes(Vector3 position, float size);
void DrawUniformGUIButtons(int number, float xPos);

//change values
void allowDebugChange(float* value , float change,const char* label);

//gui set style
void setGUIStyleSAVEFILE();
void setGUIStyleMAIN();
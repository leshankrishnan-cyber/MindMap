#pragma once

#include "raylib.h"
#include <vector>
#include <stdexcept>
#include <cmath>
#include <string>
#include <iostream>
#include "../headerfiles/DrawHelper.h"
#include "../headerfiles/textBorder.h"

//touch types
constexpr auto TOUCH_TYPE_EDGE = 0x13423;
constexpr auto TOUCH_TYPE_CENTER = 0x24342;

//gap is multiplicative ie the gap is this much fraction more than the distance between centers 
inline float gap = 0.2;

class PolyNode
{
public:
	//stored in save file
	std::string name;
	int sides;
	Vector3 color;
	int branchNumber;//-1 for root

	//generated for maths
	Boundary TextBounds;
	float sideLength = 50.0f;//will be adjusted After initalisation
	float rotation;
	Vector2 center;
	std::vector<Vector2> detectionPoly;
	Vector4 bounds;

	//generated for display
	Mesh mesh;
	Model PolyPrism;
	std::vector<Vector3> shadow;
	
	//tree management
	PolyNode* parent;
	std::vector<PolyNode*> children;
	bool showFurther = true;
	bool editing = false;

	//constuctors
	PolyNode(int sides, float rotation, Vector2 center, Vector3 color);//root
	PolyNode(int sides, PolyNode* parent, int branchNumber, Vector3 color);//parent

	//gen
	void genRoot(int sides, float rotation, Vector2 center, Vector3 color);
	void genChild(int sides, PolyNode* parent, int branchNumber, Vector3 color);
	void generateData();
	void genMesh();
	void genTextBounds();
	void genBounds();
	void genAll();
	void genShadow();

	//draw
	void drawNode();
	void drawShadow();
	void drawConnections();
	void drawPoly();
	void drawTextBoxes();
	void drawStoppers();
	void drawBounds();
	void drawAll();

	//bool
	bool IsInBounds(Vector3 p);
	int IsTouching(unsigned int type , Vector3 pos , float CheckDist);

	//load unload
	void saveToFile(std::FILE* file);
	void loadMesh();
	void closeAll();

	//helper
	int numberOfChildern(PolyNode* node);
	PolyNode* findRoot();
	int distFromRoot();
	float sizeFinder();

	//update
	void update();
	void Refresh();
};
	void loadFromFile(std::FILE* file, PolyNode* root,PolyNode* setparent ,PolyNode* current);
	
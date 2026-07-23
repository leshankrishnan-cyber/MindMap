#pragma once

#include "raylib.h"
#include <vector>
#include "colors.h"

//declarations
class PolyNode;

//modes
constexpr auto MODE_EDIT = 0;
constexpr auto MODE_VIEW = 1;
constexpr auto MODE_SELECTED = 2;

inline int mode = MODE_VIEW;

//sets the inital window
inline int screenWidth = 1000;
inline int screenHeight = 1000;

//for scaling down nodes further away 
inline float scale_factor = 0.75;

//for textBorderAnim
inline float animIndex = 0;

//camera
inline Camera camera = { 0 };
inline Vector3 cameraMovementTarget = { 0,0,0 };
inline void setupCamera()
{
	camera.position = { 0.0f, 0.0f, 300.0f };
	camera.target = { 0.0f, 0.0f, 0.0f };
	camera.up = { 1.0f, 0.0f, 0.0f };
	camera.fovy = 45.0f;
	camera.projection = CAMERA_PERSPECTIVE;
	cameraMovementTarget = camera.position;
}

//shader
inline Shader shader;
inline Vector3 lightPos;
inline void LoadShaderValues()
{
	shader = LoadShader("shaders/shader2.vert", "shaders/shader2.frag");
	//shader = LoadShader(0, 0);
	
	float lightDist = 16;
	float lightAmbientVal = 0.22;
	float lightDiffuseVal = 1.15;
	float blockAmbientVal = 2.09;
	float blockDiffuseVal = 0.65;
	lightPos = { 0,0,300 };
	SetShaderValue(shader, GetShaderLocation(shader, "lightPos"), &lightPos, SHADER_UNIFORM_VEC3);
	SetShaderValue(shader, GetShaderLocation(shader, "lightAmbientVal"), &lightAmbientVal, SHADER_UNIFORM_FLOAT);
	SetShaderValue(shader, GetShaderLocation(shader, "lightDiffuseVal"), &lightDiffuseVal, SHADER_UNIFORM_FLOAT);
	SetShaderValue(shader, GetShaderLocation(shader, "blockAmbientVal"), &blockAmbientVal, SHADER_UNIFORM_FLOAT);
	SetShaderValue(shader, GetShaderLocation(shader, "blockDiffuseVal"), &blockDiffuseVal, SHADER_UNIFORM_FLOAT);
}

//this is what needs the PolyNode declaration
inline PolyNode* selectedTarget = nullptr;

//stores colors to use on the nodes
inline std::vector<unsigned int> allColors;
inline void storeColors()
{
	allColors = { MM_COLOR_BLUE1,
		MM_COLOR_GREEN1,
		MM_COLOR_YELLOW1,
		MM_COLOR_ORANGE1,
		MM_COLOR_RED1,
		MM_COLOR_PURPLE1,
		MM_COLOR_BROWN1 };	
}

//sidebar
inline Texture2D sidebarTex = LoadTexture("resources/textures/sidebar/sidebar.png");

inline Rectangle srcTop = { 0,0,402,41 };
inline Rectangle srcMid = { 0,41,402,40 };
inline Rectangle srcBot = { 0,81,402,41 };



inline float speed = 100;
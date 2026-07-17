#pragma once

#include "raylib.h"

class PolyNode;

constexpr auto MODE_EDIT = 0;
constexpr auto MODE_VIEW = 1;
constexpr auto MODE_SELECTED = 2;

inline float TargetRadius = 30.0f;
inline float scale_factor = 0.75;
inline float animIndex = 0;



inline int screenWidth = 1000;
inline int screenHeight = 1000;
inline Camera camera = { 0 };
inline Shader shader;

inline int mode = MODE_VIEW;

inline Vector3 lightPos;
inline PolyNode* selectedTarget = nullptr;


inline void setupCamera()
{
	camera.position = { 0.0f, 0.0f, 300.0f };
	camera.target = { 0.0f, 0.0f, 0.0f };
	camera.up = { 1.0f, 0.0f, 0.0f };
	camera.fovy = 45.0f;
	camera.projection = CAMERA_PERSPECTIVE;
}

inline void LoadShaderValues()
{
	shader = LoadShader("shaders/shader2.vert", "shaders/shader2.frag");
	//shader = LoadShader(0, 0);
	
	float lightDist = 16;
	float lightAmbientVal = 0.22;
	float lightDiffuseVal = 1.15;
	float blockAmbientVal = 2.09;
	float blockDiffuseVal = 0.65;
	SetShaderValue(shader, GetShaderLocation(shader, "lightAmbientVal"), &lightAmbientVal, SHADER_UNIFORM_FLOAT);
	SetShaderValue(shader, GetShaderLocation(shader, "lightDiffuseVal"), &lightDiffuseVal, SHADER_UNIFORM_FLOAT);
	SetShaderValue(shader, GetShaderLocation(shader, "blockAmbientVal"), &blockAmbientVal, SHADER_UNIFORM_FLOAT);
	SetShaderValue(shader, GetShaderLocation(shader, "blockDiffuseVal"), &blockDiffuseVal, SHADER_UNIFORM_FLOAT);
}
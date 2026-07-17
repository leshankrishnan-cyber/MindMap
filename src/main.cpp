#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"


#include "rlgl.h"
#include <string>
#include <iostream>
#include <vector>
#include <filesystem>
#include "../headerfiles/PolyNode.h"
#include "../headerfiles/vecOper.h"
#include "../headerfiles/DrawHelper.h"
#include "../headerfiles/globals.h"
#include "../headerfiles/colors.h"


#include <cstring>

namespace fs = std::filesystem;

int main()
{
    InitWindow(600, 300, "Select Save");

	
	

	 //Global
	GuiSetStyle(DEFAULT, TEXT_SIZE, 20);
	GuiSetStyle(DEFAULT, TEXT_SPACING, 1);

	// Buttons
	GuiSetStyle(BUTTON, BORDER_WIDTH, 0);
	GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, 0xf9b17aff);
	GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, 0xf9b17aaa);
	GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, ColorToInt(MM_COLOR_BG));
	GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
	GuiSetStyle(BUTTON, TEXT_COLOR_FOCUSED, ColorToInt(BLACK));
	GuiSetStyle(BUTTON, TEXT_COLOR_PRESSED, ColorToInt(BLACK));

	// Textbox
	GuiSetStyle(TEXTBOX, BORDER_WIDTH, 1);
	GuiSetStyle(TEXTBOX, BASE_COLOR_NORMAL, ColorToInt(GRAY));
	GuiSetStyle(TEXTBOX, BASE_COLOR_FOCUSED, ColorToInt(GRAY));
	GuiSetStyle(TEXTBOX, BASE_COLOR_PRESSED, ColorToInt(DARKGRAY));

	GuiSetStyle(TEXTBOX, TEXT_COLOR_NORMAL, ColorToInt(WHITE));
	GuiSetStyle(TEXTBOX, TEXT_COLOR_FOCUSED, ColorToInt(WHITE));
	GuiSetStyle(TEXTBOX, TEXT_COLOR_PRESSED, ColorToInt(WHITE));

	// Dropdown
	GuiSetStyle(DROPDOWNBOX, BORDER_WIDTH, 0);
	GuiSetStyle(DROPDOWNBOX, BASE_COLOR_NORMAL, ColorToInt(LIGHTGRAY));
	GuiSetStyle(DROPDOWNBOX, BASE_COLOR_FOCUSED, ColorToInt(GRAY));
	GuiSetStyle(DROPDOWNBOX, BASE_COLOR_PRESSED, ColorToInt(DARKGRAY));

	GuiSetStyle(DROPDOWNBOX, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
	GuiSetStyle(DROPDOWNBOX, TEXT_COLOR_FOCUSED, ColorToInt(BLACK));
	GuiSetStyle(DROPDOWNBOX, TEXT_COLOR_PRESSED, ColorToInt(WHITE));

    // ---------------- Load save files ----------------

    std::vector<std::string> saves;

    if (fs::exists("saves"))
    {
        for (const auto& entry : fs::directory_iterator("saves"))
        {
            if (entry.is_regular_file())
            {
                saves.push_back(entry.path().stem().string());
            }
        }
    }

    // Build dropdown string
    std::string dropdownItems;

    for (size_t i = 0; i < saves.size(); i++)
    {
        dropdownItems += saves[i];

        if (i != saves.size() - 1)
            dropdownItems += ";";
    }

    // ---------------- GUI State ----------------

    int activeSave = 0;
    bool dropdownEdit = false;

    char saveName[128] = "";
    bool saveNameEdit = false;

    std::string saveFileName;

    // ------------------------------------------------

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(MM_COLOR_BG);

		DrawText("Existing Saves", 40, 120, 20, Color{ 248, 177, 121 ,255 });

        if (GuiDropdownBox(
            { 40, 150, 250, 30 },
            dropdownItems.c_str(),
            &activeSave,
            dropdownEdit))
        {
            dropdownEdit = !dropdownEdit;

            // Copy selected save into textbox
            if (!dropdownEdit && !saves.empty())
            {
                strcpy(saveName, saves[activeSave].c_str());
            }
        }

        DrawText("Save Name", 40, 30, 20, Color{ 248, 177, 121 ,255 });

        if (GuiTextBox(
            { 40, 60, 250, 30 },
            saveName,
            sizeof(saveName),
            saveNameEdit))
        {
            saveNameEdit = !saveNameEdit;
        }

        if (GuiButton({ 320, 60, 150, 30 }, "Continue"))
        {
            if (strlen(saveName) > 0)
                saveFileName = saveName;
            else if (!saves.empty())
                saveFileName = saves[activeSave];

            if (!saveFileName.empty())
                break;
        }

		

        EndDrawing();
    }

    CloseWindow();

   


	// 1. Initialize window


	namespace fs = std::filesystem;

	if (!fs::exists("saves"))
	{
		fs::create_directory("saves");
	}


	//setup environment
	

	

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(screenWidth, screenHeight, "MindMap");

	GuiSetFont(GetFontDefault());

	SetTargetFPS(60);
	setupCamera();
	LoadShaderValues();

	PolyNode root(6, 0.0f, { 0,0 }, { 0,1,1 });

	//load save file from saves folder
	FILE* saveFile = std::fopen(TextFormat("saves/%s.txt", saveFileName.c_str()), "r");
	if (saveFile != nullptr) {
		loadFromFile(saveFile, &root, nullptr, &root);
		std::fclose(saveFile);
	}


	lightPos = { 0,0,300 };
	SetShaderValue(shader, GetShaderLocation(shader, "lightPos"), &lightPos, SHADER_UNIFORM_VEC3);
	animIndex = 0;



	GuiSetStyle(TEXTBOX, BORDER_WIDTH, 0);
	GuiSetStyle(TEXTBOX, BASE_COLOR_NORMAL, ColorToInt(BLANK));
	GuiSetStyle(TEXTBOX, BASE_COLOR_FOCUSED, ColorToInt(BLANK));
	GuiSetStyle(TEXTBOX, BASE_COLOR_PRESSED, ColorToInt(BLANK));

	GuiSetStyle(TEXTBOX, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
	GuiSetStyle(TEXTBOX, TEXT_COLOR_FOCUSED, ColorToInt(BLACK));
	GuiSetStyle(TEXTBOX, TEXT_COLOR_PRESSED, ColorToInt(BLACK));

	//GuiSetStyle(DEFAULT, TEXT_SPACING , 20);




	while (!WindowShouldClose()) {



		BeginDrawing();
		if (IsWindowResized())
		{
			screenHeight = GetScreenHeight();
			screenWidth = GetScreenWidth();
		}


		ClearBackground(MM_COLOR_BG);

		BeginShaderMode(shader);


		if ((mode == MODE_EDIT) || (mode == MODE_VIEW)) {
			if (selectedTarget != nullptr)selectedTarget = nullptr;
			//deal with camera movement
			camera.up = { 1.0f, 0.0f, 0.0f };
			Vector3 mousePosBeforeZoom = screenPointToPlane(GetMousePosition());

			float wheel = GetMouseWheelMove();
			camera.position.z -= wheel * 4 * camera.position.z * 0.01;
			clamp(&camera.position.z, 30, 5000);

			Vector3 mousePosAfterZoom = screenPointToPlane(GetMousePosition());

			camera.position -= mousePosAfterZoom - mousePosBeforeZoom;
			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
			{
				Vector2 delta = GetMouseDelta();
				delta *= (camera.position.z * 2 * tan(camera.fovy * 0.5f * DEG2RAD)) / screenWidth;
				camera.position.x += delta.y;
				camera.position.y += delta.x;
			}
			camera.target = { camera.position.x,camera.position.y,0 };

		}
		if (mode == MODE_SELECTED)
		{
			Vector2 center = selectedTarget->center;
			float sideLength = selectedTarget->sideLength;
			float sides = selectedTarget->sides;

			camera.position = { center.x, center.y, sideLength / (2 * tanf(PI / (sides))) * 4 };
			camera.target = { center.x, center.y,0 };
		}
		//mode selection
		if ((mode == MODE_EDIT)&&IsKeyPressed(KEY_M))
		{
			mode = MODE_VIEW;
		}
		else if((mode == MODE_VIEW) && IsKeyPressed(KEY_M))
		{
			mode = MODE_EDIT;
		}
		


		BeginMode3D(camera);
		EndShaderMode();
		//DrawSphere({ 0,0,0 }, 30, RED);
		
		root.update();
		root.drawAll();
		EndMode3D();
		EndShaderMode();
		EndDrawing();

		if (mode == MODE_EDIT)DrawText("Mode: Edit", 10, 10, 20, WHITE);
		if (mode == MODE_VIEW)DrawText("Mode: View", 10, 10, 20, WHITE);
		if (mode == MODE_SELECTED)DrawText("Mode: Selected", 10, 10, 20, WHITE);
		if (IsKeyPressed(KEY_E))root.Refresh();

		animIndex += 0.01;
		wrap(&animIndex, 0, 1);

		
	}
	
	//unload all
	FILE* file = std::fopen(TextFormat("saves/%s.txt", saveFileName.c_str()), "w");
	root.saveToFile(file);
	std::fclose(file);
	CloseWindow();

    return 0;
}
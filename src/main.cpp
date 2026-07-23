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
	//-------------------start of save file selector

	//open savefile selector
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(600, 300, "Select Save");
	setGUIStyleSAVEFILE();

    //Load save files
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

    std::string dropdownItems = buildDropdownString(saves);

    //GUI State

    int activeSave = 0;
    bool dropdownEdit = false;

    char saveName[128] = "";
    bool saveNameEdit = false;

    std::string saveFileName;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(HexToColor(MM_COLOR_BG));

		DrawText("Existing Saves", 40, 120, 20, HexToColor(MM_COLOR_UI_ORANGE));

        if (GuiDropdownBox({ 40, 150, 250, 30 },dropdownItems.c_str(),&activeSave,dropdownEdit))
        {
            dropdownEdit = !dropdownEdit;

            // Copy selected save into textbox
            if (!dropdownEdit && !saves.empty())
            {
                strcpy(saveName, saves[activeSave].c_str());
            }
        }

        DrawText("Save Name", 40, 30, 20, HexToColor(MM_COLOR_UI_ORANGE));

        if (GuiTextBox({ 40, 60, 250, 30 },saveName,sizeof(saveName),saveNameEdit))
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
	
	//------------------------------end of save file selector


	//------------------------------start of main window

	//may change this to actually save anywhere
	if (!fs::exists("saves"))
	{
		fs::create_directory("saves");
	}

	//reset the window
	
	SetWindowSize(screenWidth, screenHeight);
	SetWindowTitle(saveFileName.c_str());
	SetTargetFPS(60);

	//setup all globals
	setupCamera();
	LoadShaderValues();
	storeColors();;

	//all rendering starts from this root 
	// may change to a vector of polynodes which contain all available nodes to 
	// avoid floating Pointers

	PolyNode root(6, 0.0f, { 0,0 }, ColorToVec3(WHITE));

	//load save file from saves folder
	FILE* saveFile = std::fopen(TextFormat("saves/%s.txt", saveFileName.c_str()), "r");

	if (saveFile != nullptr) {
		loadFromFile(saveFile, &root, nullptr, &root);
		std::fclose(saveFile);
	}

	setGUIStyleMAIN();

	while (!WindowShouldClose()) {

		BeginDrawing();

		ClearBackground(HexToColor(MM_COLOR_BG));
	
		BeginShaderMode(shader);

		if (IsWindowResized())
		{
			screenHeight = GetScreenHeight();
			screenWidth = GetScreenWidth();
		}
	

		if ((mode == MODE_EDIT) || (mode == MODE_VIEW)) {
			//clean up after selected mode ends
			if (selectedTarget != nullptr)selectedTarget = nullptr;

			//deal with camera movement----

			Vector3 mousePosBeforeZoom = screenPointToPlane(GetMousePosition());

			//height adjust
			float wheel = GetMouseWheelMove();
			camera.position.z -= wheel * 4 * camera.position.z * 0.01;
			clamp(&camera.position.z, 30, 5000);

			Vector3 mousePosAfterZoom = screenPointToPlane(GetMousePosition());

			//adjustment to make sure mouse zoom is centered
			camera.position -= mousePosAfterZoom - mousePosBeforeZoom;

			//position drag adjust
			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
			{
				Vector2 delta = GetMouseDelta();
				delta *= (camera.position.z * 2 * tan(camera.fovy * 0.5f * DEG2RAD)) / screenWidth;
				camera.position.x += delta.y;
				camera.position.y += delta.x;
			}
			camera.target = { camera.position.x,camera.position.y,0 };
			cameraMovementTarget = camera.position;
		}


		//mode toggle
		if ((mode == MODE_EDIT)&&IsKeyPressed(KEY_M))
		{
			mode = MODE_VIEW;
		}
		else if((mode == MODE_VIEW) && IsKeyPressed(KEY_M))
		{
			mode = MODE_EDIT;
		}
		
		//delegate drawing to polynode class
		BeginMode3D(camera);
		EndShaderMode();
		root.update();
		root.drawAll();
		EndMode3D();
		
		if (mode == MODE_SELECTED)
		{
			Vector2 center = selectedTarget->center;
			float sideLength = selectedTarget->sideLength;
			float sides = selectedTarget->sides;

			//shift camera to target
			camera.position = { center.x, center.y, sideLength / (2 * tanf(PI / (sides))) * 4 };
			camera.target = { camera.position.x,camera.position.y,0 };

			//sidebar 
			float sidebarWidth = 200;
			float sidebarXpos = screenWidth - sidebarWidth;

			/*top*/DrawTexturePro(sidebarTex,srcTop,{ sidebarXpos,0,sidebarWidth,41 },{ 0,0 },0,WHITE);
			/*middle*/DrawTexturePro(sidebarTex,srcMid,{ sidebarXpos,41,sidebarWidth,(float)screenHeight - 82 },{ 0,0 },0,WHITE);
			/*bottom*/DrawTexturePro(sidebarTex,srcBot,{ sidebarXpos,(float)screenHeight - 32,sidebarWidth,41 },{ 0,0 },0,WHITE);

			DrawUniformGUIButtons(7, screenWidth - sidebarWidth / 2);
		}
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
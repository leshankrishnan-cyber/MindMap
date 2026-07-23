#include "../headerfiles/DrawHelper.h"
#include "rlgl.h"
#include "raygui.h"
#include "../headerfiles/PolyNode.h"
#include "../headerfiles/colors.h"


//gen
std::vector<Vector2> genPolygon(int sides ,float radius,float rotation)
{
	std::vector<Vector2> polygon;
	polygon.assign(sides, { 0,0 });
	for (int i = 0; i < sides; i++)
	{
		float angle = (2.0f * PI * i) / sides + rotation;

		float x = cosf(angle) * radius;
		float z = sinf(angle) * radius;

		polygon[i] = { x,z };
	}
	return polygon;
}

Mesh GenPolygonPrismMesh(int sides, float radius, float height )
{
	Mesh mesh = { 0 };

	if (sides < 3) return mesh;

	const int vertexCount = sides + sides + 2;              
	const int triangleCount =sides + sides + sides * 2;       

	mesh.vertexCount = triangleCount * 3;
	mesh.triangleCount = triangleCount;

	mesh.vertices = (float*)MemAlloc(mesh.vertexCount * 3 * sizeof(float));
	mesh.normals = (float*)MemAlloc(mesh.vertexCount * 3 * sizeof(float));

	int v = 0;

	auto AddVertex = [&](Vector3 pos, Vector3 normal)
		{
			mesh.vertices[v * 3 + 0] = pos.x;
			mesh.vertices[v * 3 + 1] = pos.y;
			mesh.vertices[v * 3 + 2] = pos.z;

			mesh.normals[v * 3 + 0] = normal.x;
			mesh.normals[v * 3 + 1] = normal.y;
			mesh.normals[v * 3 + 2] = normal.z;

			v++;
		};

	float halfH = height * 0.5f;

	std::vector<Vector3> top(sides);
	std::vector<Vector3> bottom(sides);
	
	for (int i = 0; i < sides; i++)
	{
		float angle = (2.0f * PI * i) / sides;

		float x = cosf(angle) * radius;
		float y = sinf(angle) * radius;

		top[i] = { x ,y,halfH};
		bottom[i] = { x,y, -halfH };
	}

	Vector3 topCenter = { 0,0, halfH };

	for (int i = 0; i < sides; i++)
	{
		int next = (i + 1) % sides;

		AddVertex(topCenter, { 0, 0, 1 });
		AddVertex(top[i], { 0, 0, 1 });
		AddVertex(top[next], { 0, 0, 1 });
	}

	
	Vector3 bottomCenter = { 0,0, -halfH };

	for (int i = 0; i < sides; i++)
	{
		int next = (i + 1) % sides;

		AddVertex(bottomCenter, { 0,0, -1 });
		AddVertex(bottom[next], { 0,0, -1 });
		AddVertex(bottom[i], { 0,0, -1 });
	}

	
	for (int i = 0; i < sides; i++)
	{
		int next = (i + 1) % sides;

		Vector3 p0 = bottom[i];
		Vector3 p1 = bottom[next];
		Vector3 p2 = top[next];
		Vector3 p3 = top[i];

		Vector3 edge1 = p1 - p0;
		Vector3 edge2 = p3 - p0;

		Vector3 normal = norm(
			cross(edge1, edge2)
		);

		// Triangle 1
		AddVertex(p0, normal);
		AddVertex(p1, normal);
		AddVertex(p2, normal);

		// Triangle 2
		AddVertex(p0, normal);
		AddVertex(p2, normal);
		AddVertex(p3, normal);
	}

	UploadMesh(&mesh, false);

	return mesh;
}

//conversions
Vector3 screenPointToPlane(Vector2 screenPoint)
{
	Vector2 screenCenter = { screenWidth / 2.0f, screenHeight / 2.0f };
	Vector2 screenOffset = screenPoint - screenCenter;
	Vector3 screenOffsetVec3 = {-screenOffset.y, -screenOffset.x,0.0f };
	float fovx = 2.0f * atan(tan(camera.fovy * DEG2RAD * 0.5f) * (screenWidth / screenHeight)) * RAD2DEG;
	Vector3 actual = {2*screenOffsetVec3.x*camera.position.z*tan(camera.fovy * 0.5f * DEG2RAD)/screenWidth,2*screenOffsetVec3.y*camera.position.z*tan(fovx * 0.5f * DEG2RAD)/screenHeight,0.0f };
	actual += camera.target;
	
	return actual;
}

Color HexToColor(unsigned int rgba)
{
	return {
		(unsigned char)((rgba >> 24) & 0xFF), // R
		(unsigned char)((rgba >> 16) & 0xFF), // G
		(unsigned char)((rgba >> 8) & 0xFF),  // B
		(unsigned char)(rgba & 0xFF)          // A
	};
}

Vector3 ColorToVec3(Color c)
{
	return {c.r/255.0f,c.g/255.0f,c.b/255.0f};
}

std::string buildDropdownString(std::vector<std::string>& saves) 
{
	std::string dropdownItems="";

	for (size_t i = 0; i < saves.size(); i++)
	{
		dropdownItems += saves[i];

		if (i != saves.size() - 1)
			dropdownItems += ";";
	}

	return dropdownItems;
}


//draw
void drawOrientationAxes(Vector3 position, float size)
{
	EndShaderMode();
	Vector3 xAxisEnd = position + Vector3{ size, 0.0f, 0.0f };
	Vector3 yAxisEnd = position + Vector3{ 0.0f, size, 0.0f };
	Vector3 zAxisEnd = position + Vector3{ 0.0f, 0.0f, size };
	DrawCylinderEx(position, xAxisEnd, 1.0f, 1.0f, 10, RED);
	DrawCylinderEx(position, yAxisEnd, 1, 1, 10, GREEN);
	DrawCylinderEx(position, zAxisEnd, 1, 1, 10, BLUE);
	BeginShaderMode(shader);

}

void DrawUniformGUIButtons(int number , float xPos)
{
	float ButtonGap = (float)screenHeight / (float)(number + 1);

	float currentYpos = ButtonGap;

	float ButtonSize = 20;

	GuiSetStyle(BUTTON, BORDER_WIDTH, 5);

	GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
	GuiSetStyle(BUTTON, TEXT_COLOR_FOCUSED, ColorToInt(BLACK));
	GuiSetStyle(BUTTON, TEXT_COLOR_PRESSED, ColorToInt(BLACK));

	GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, ColorToInt(BLACK));
	GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, ColorToInt(WHITE));
	GuiSetStyle(BUTTON, BORDER_COLOR_PRESSED, ColorToInt(WHITE));

	GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, ColorToInt(WHITE));

	for (int i = 0;i < number;i++)
	{
		GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, allColors[i]);
		GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, allColors[i]);

		
		Rectangle ButtonBounds = {xPos-ButtonSize,currentYpos-ButtonSize,2*ButtonSize,2 * ButtonSize };
		if (GuiButton(ButtonBounds, ""))
		{
			selectedTarget->color = ColorToVec3(HexToColor(allColors[i]));
		}
		currentYpos += ButtonGap;
	}
}

//change values
void allowDebugChange(float* value,float change,const char* label)
{
	if (IsKeyDown(KEY_R)) *value += change;
	if (IsKeyDown(KEY_F)) *value -= change;

	DrawText(TextFormat("%s: %.2f", label, *value), 10, 50, 20, BLACK);
}

//gui set style
void setGUIStyleSAVEFILE()
{
	//Global
	GuiSetStyle(DEFAULT, TEXT_SIZE, 20);
	GuiSetStyle(DEFAULT, TEXT_SPACING, 1);

	// Buttons
	GuiSetStyle(BUTTON, BORDER_WIDTH, 0);
	GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, MM_COLOR_UI_ORANGE);
	GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, MM_COLOR_UI_ORANGE_PRESSED);
	GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, MM_COLOR_BG);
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
}

void setGUIStyleMAIN() {

	GuiSetStyle(TEXTBOX, BORDER_WIDTH, 0);
	GuiSetStyle(TEXTBOX, BASE_COLOR_NORMAL, ColorToInt(BLANK));
	GuiSetStyle(TEXTBOX, BASE_COLOR_FOCUSED, ColorToInt(BLANK));
	GuiSetStyle(TEXTBOX, BASE_COLOR_PRESSED, ColorToInt(BLANK));

	GuiSetStyle(TEXTBOX, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
	GuiSetStyle(TEXTBOX, TEXT_COLOR_FOCUSED, ColorToInt(BLACK));
	GuiSetStyle(TEXTBOX, TEXT_COLOR_PRESSED, ColorToInt(BLACK));
}



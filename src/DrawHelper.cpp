#include "../headerfiles/DrawHelper.h"
#include "rlgl.h"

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

void allowDebugChange(float* value,float change,const char* label)
{
	if (IsKeyDown(KEY_R)) *value += change;
	if (IsKeyDown(KEY_F)) *value -= change;

	
	DrawText(TextFormat("%s: %.2f", label, *value), 10, 50, 20, BLACK);
}
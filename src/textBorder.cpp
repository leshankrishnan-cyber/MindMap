#include "../headerfiles/textBorder.h"



void Boundary::draw(Vector2 position) {

	position = GetWorldToScreen({ position.x, position.y, 0.0f }, camera);
	for (size_t i = 0; i < points.size(); i++) {
		Vector2 p1 = Vector2Add({ -points[i].y, -points[i].x }, position);
		Vector2 p2 = Vector2Add({ -points[(i + 1) % points.size()].y, -points[(i + 1) % points.size()].x }, position);
			
		DrawLineEx(p1, p2, thickness, BLACK);
		DrawCircleV(p1, thickness / 2, BLACK);
		DrawCircleV(p2, thickness / 2, BLACK);
	}
}

void Boundary::drawDotted(Vector2 position, float q, float r)
{
	position = GetWorldToScreen({ position.x, position.y, 0.0f }, camera);
	for (size_t i = 0; i < points.size(); i++) {
		Vector2 p1 = Vector2Add({ -points[i].y, -points[i].x }, position);
		Vector2 p2 = Vector2Add({ -points[(i + 1) % points.size()].y, -points[(i + 1) % points.size()].x }, position);

		float k = r / (Vector2Distance(p1, p2));

		float t1 = 2 * q * k;

		DrawLineEx(p1, Vector2Lerp(p1, p2, Clamp(t1 - k, 0, 1)), thickness, BLACK);
		while (t1 <= 1)
		{
			Vector2 smallP1 = Vector2Lerp(p1, p2, t1);
			Vector2 smallP2 = Vector2Lerp(p1, p2, (t1 + k > 1 ? 1 : t1 + k));
			DrawLineEx(smallP1, smallP2, thickness, BLACK);
			t1 += 2 * k;
		}
		DrawCircleV(p1, thickness / 2, BLACK);
		DrawCircleV(p2, thickness / 2, BLACK);
	}

}

Boundary::Boundary(std::vector<Vector2> pts, float thick) : points(pts), thickness(thick) {}

//todo : highly inefficient, optimize this function
std::vector<Vector2> genCutOffPolyBoundary(int sides, float radius, float rotation, float cutoff)//Rdius is external radius of polygon 
{

	radius = radius / cosf(PI / sides)*1.4;

	std::vector<Vector2> points;
	//making a polygon into points
	for (int i = 0; i < sides; i++) {
		float angle = (float)i / sides * 2 * PI+rotation;
		float x = cos(angle) * radius;
		float y = sin(angle) * radius;

		points.push_back({ x, y });
	}
	std::vector<float> t0(sides, 0);
	std::vector<float> t1(sides, 0);
	std::vector<Vector2> newPoints;

	/*the line joining p1 and p2 is p1 + t * (p2 - p1)  so we find the intersection t values then use those to 
	find the intersection points */

	for (int i = 0; i < sides; i++) {
		float P1 = points[i].x;
		float P2 = points[(i + 1) % sides].x;

		t0[i] = (cutoff - P1) / (P2 - P1);
		t1[i] = (-cutoff - P1) / (P2 - P1);

		if (t0[i] > 0 && t0[i] < 1) {
			Vector2 newPoint = Vector2Lerp(points[i], points[(i + 1) % sides], t0[i]);
			newPoints.push_back(newPoint);
		}
		if (t1[i] > 0 && t1[i] < 1) {
			Vector2 newPoint = Vector2Lerp(points[i], points[(i + 1) % sides], t1[i]);
			newPoints.push_back(newPoint);
		}
	}
	//inefficent to remake the polygon
	std::vector<Vector2> points2;
	for (int i = 0; i < sides; i++) {
		float angle = (float)i / sides * 2 * PI+rotation;
		float x = cos(angle) * radius;
		float y = sin(angle) * radius;
		if ((x < cutoff) && (x > -cutoff))
			points2.push_back({ x, y });
	}

	//inefficent to just add the new points to the polygon and sort them by angle
	for (Vector2 V : newPoints) {
		points2.push_back(V);
	}
	
	
	std::sort(points2.begin(), points2.end(),
		[](const Vector2& a, const Vector2& b)
		{
			return std::atan2(a.y, a.x) < std::atan2(b.y, b.x);
		});
		
	return points2;
}



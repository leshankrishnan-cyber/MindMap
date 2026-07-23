#include "../headerfiles/PolyNode.h"

#include "raygui.h"

Color TransparentRed = { 255,0,0,10 };

//holds the node name while editing
char buffer[256] = "ERR";

/* list of functions to add
* 
* 
* 
* 
* 
*/

//constructors (simply wraps over gen)
	PolyNode::PolyNode(int sides, float rotation, Vector2 center, Vector3 color)//for root
	{
		genRoot(sides,rotation,center,color);
	}

	PolyNode::PolyNode(int sides, PolyNode* parent, int branchNumber, Vector3 color)
	{
		genChild(sides,  parent, branchNumber, color);
	}


//gen
	void PolyNode::genRoot(int sides, float rotation, Vector2 center, Vector3 color)
	{
		this->name = "Root";
		this->sides = sides;
		this->rotation = rotation;
		this->center = center;
		this->color = color;
		this->parent = nullptr;
		this->branchNumber = -1;
		this->children.assign(sides, nullptr);
		sideLength = 100.0f;
		genAll();
		loadMesh();
	}

	void PolyNode::genChild(int sides, PolyNode* parent, int branchNumber, Vector3 color)
	{
		this->sides = sides;
		this->parent = parent;
		this->branchNumber = branchNumber;
		this->color = color;
		name = "Child";
		children.assign(sides, nullptr);
		parent->children.at(branchNumber) = this;
		sideLength = sizeFinder();
		genAll();
		loadMesh();
	}

	void PolyNode::generateData()
	{
		float child_angle = PI / (sides);
		float child_radius = sideLength / (2 * tanf(child_angle));
		if (parent != nullptr)
		{
			float parental_angle = PI / (parent->sides);
			float parent_radius = parent->sideLength / (2 * tanf(parental_angle));

			float offset_angle = parent->rotation + parental_angle * (2 * branchNumber + 1);
			Vector2 offset = { cosf(offset_angle), sinf(offset_angle) };
			float cofac = (float)this->sides / (float)parent->sides;
			float center_distance = (parent_radius + child_radius)*(1+gap*cofac);
			
			center = { parent->center.x + offset.x * center_distance, parent->center.y + offset.y * center_distance };
			
			rotation = offset_angle + PI - child_angle;
			
		}	
		detectionPoly = genPolygon(sides, sideLength / (2 * sinf(child_angle)),rotation);
		genTextBounds();
	}

	void PolyNode::genMesh()
	{
		mesh = GenPolygonPrismMesh(sides, sideLength / (2 * sinf(PI / (sides))), 10.0f);
	}

	void PolyNode::genTextBounds()
	{
		const char* text = name.c_str();
		int fontSize = 40;

		// Measure the text
		Vector2 size = MeasureTextEx(GetFontDefault(), text, fontSize, 1);

		float minsize = fmin(screenHeight, screenWidth);

		float target = sideLength / (2 * sinf(PI / (sides))) * minsize / (2*camera.position.z*tan(camera.fovy/2))*50.0f; // Adjust the multiplier as needed

		fontSize = target / size.x;

		size = MeasureTextEx(GetFontDefault(), text, fontSize, 1);

		TextBounds = Boundary(genCutOffPolyBoundary(sides,size.x / 2, rotation, size.y / 2), 1.5f * screenWidth / (2 * camera.position.z * tan(camera.fovy / 2)));
	}

	void PolyNode::genBounds()
	{
		bounds.x = detectionPoly[0].x;
		bounds.y = detectionPoly[0].y;
		bounds.z = detectionPoly[0].x;
		bounds.w = detectionPoly[0].y;
		for (Vector2 vec : detectionPoly)
		{
			bounds.x = fmin(vec.x, bounds.x);
			bounds.y = fmin(vec.y, bounds.y);
			bounds.z = fmax(vec.x, bounds.z);
			bounds.w = fmax(vec.y, bounds.w);			
		}
	}

	void PolyNode::genAll()
	{
		generateData();
		genMesh();
	}



//draw
	void PolyNode::drawNode()
	{
		drawPoly();
		
		EndShaderMode();

		drawShadow();

		drawConnections();
		
			EndMode3D();
			
			drawTextBoxes();


		BeginShaderMode(shader);
			BeginMode3D(camera);
	}

	//yes-3d no-shader
	void PolyNode::drawShadow()
	{
		for (int i = 1;i < detectionPoly.size() - 1; i++)
		{
			auto convert = [this](Vector2 v) -> Vector3 {
				float R = 10;
				float theta = 155;
				Vector2 drift = Vector2{ cos(theta * DEG2RAD),sin(theta * DEG2RAD) } * R;
				Vector3 ans = { v.x + center.x + drift.x,v.y + center.y + drift.y,-5.0 };
				return ans;
				};
			DrawTriangle3D(convert(detectionPoly[0]), convert(detectionPoly[i]), convert(detectionPoly[i + 1]), BLACK);
		}
		for (PolyNode* child : children)
		{
			if (child != nullptr) {
				if (child->showFurther)
				{
					child->drawShadow();
				}
				
			}
		}

	} 

	//yes-3d no-shader
	void PolyNode::drawConnections() {
		if (parent != nullptr)DrawCylinderEx({ center.x,center.y,0.0f }, { parent->center.x,parent->center.y,0.0f }, 1.0f, 1.0f, 10, RAYWHITE);
		for (PolyNode* child : children)
		{
			if (child != nullptr) {
				if (child->showFurther)
				{
					child->drawConnections();
				}

			}
		}
	}

	//yes-3d yes-shader
	void PolyNode::drawPoly() {
		SetShaderValue(shader, GetShaderLocation(shader, "color"), &color, SHADER_UNIFORM_VEC3);

		generateData();

		DrawModelEx(PolyPrism, { center.x,center.y,0.0f }, { 0,0,1 }, rotation * RAD2DEG, { 1,1,1 }, RED);

		for (PolyNode* child : children)
		{
			if (child != nullptr) {
				if (child->showFurther)
				{
					child->drawPoly();
				}

			}
		}
	}

	//no-3d no-shader
	void PolyNode::drawTextBoxes() {
		Vector2 screenPos = GetWorldToScreen({ center.x,center.y,0.0f }, camera);

		const char* text = name.c_str();
		int fontSize = 40;

		float minsize = fmin(screenHeight, screenWidth);

		float target = sideLength / (2 * tanf(PI / (sides))) * 50.0f * minsize / (2 * camera.position.z * tan(camera.fovy / 2));

		// Measure the text
		Vector2 size = MeasureTextEx(GetFontDefault(), text, fontSize, 1);
		fontSize = target / size.x;

		size = MeasureTextEx(GetFontDefault(), text, fontSize, 1);

		// Compute centered position
		Vector2 pos = {
			screenPos.x - (size.x) / 2.0f,
			screenPos.y - (size.y) / 2.0f
		};

		// Draw

		if (this != selectedTarget)
		{
			if (editing)
			{
				name = buffer;
				editing = false;
			}
			if(fontSize>1)DrawText(text, (int)pos.x, (int)pos.y, fontSize, BLACK);
		}
		else
		{
			if (!editing)
			{
				strcpy(buffer, name.c_str());
				editing = true;
			}

			Rectangle bounds = { screenPos.x - (size.x) / 2.0f,screenPos.y - (size.y) / 2.0f ,size.x,size.y };

			GuiSetStyle(DEFAULT, TEXT_SIZE, fontSize);
		
			GuiTextBox(bounds, buffer, sizeof(buffer), true);

			if (editing && IsKeyPressed(KEY_ENTER))
			{
				name = buffer;
				editing = false;
				mode = MODE_VIEW;
			}
		}


		if (this == selectedTarget)TextBounds.drawDotted(center, animIndex, 10);
		else TextBounds.draw(center);


		for (PolyNode* child : children)
		{
			if (child != nullptr) {
				if (child->showFurther)
				{
					child->drawTextBoxes();
				}

			}
		}
	}

	void PolyNode::drawStoppers()
	{
		for (PolyNode* child : children)
		{
			if (child != nullptr) {
				if (child->showFurther)
				{
					child->drawStoppers();
				}
				else
				{
					
					Vector2 p1 = child->parent->detectionPoly[child->branchNumber] + child->parent->center;
					Vector2 p_1 = GetWorldToScreen({ p1.x,p1.y,0 }, camera);

					Vector2 p2 = child->parent->detectionPoly[(child->branchNumber + 1) % (child->parent->sides)] + child->parent->center;
					Vector2 p_2 = GetWorldToScreen({ p2.x,p2.y,0 }, camera);
					
					float t = 5.0f * screenWidth / (2 * camera.position.z * tan(camera.fovy / 2));
					DrawLineEx(p_1, p_2, t, RED);
					DrawCircleV(p_1, t / 2, RED);
					DrawCircleV(p_2, t / 2, RED);
					
				}
			}
		}
	}

	void PolyNode::drawBounds()
	{
		genBounds();

		EndShaderMode();
			DrawCube({ center.x,center.y,0.0f }, bounds.z - bounds.x, bounds.w - bounds.y, 10.0, TransparentRed);
		BeginShaderMode(shader);
	}

	void PolyNode::drawAll()
	{
		EndShaderMode();
		EndMode3D();

		BeginMode3D(camera);
		drawShadow();
		drawConnections();
		BeginShaderMode(shader);
		drawPoly();
		EndShaderMode();
		EndMode3D();

		drawTextBoxes();
		drawStoppers();

		
	}


//bool
	bool PolyNode::IsInBounds(Vector3 p)
	{
		genBounds();
		if ((p.x > bounds.x+center.x) && (p.y > bounds.y+center.y) && 
			(p.x < bounds.z+center.x) && (p.y < bounds.w+center.y)) return true;
		return false;
	}

	int PolyNode::IsTouching(unsigned int type, Vector3 point, float checkDist)
	{
		//if (!IsInBounds(point))return -1;

		std::vector<Vector2> checkPoints(detectionPoly.size());

		switch (type) {
		case TOUCH_TYPE_EDGE:

			for (size_t i = 0;i < detectionPoly.size() - 1;i++)
			{
				checkPoints.at(i) = (detectionPoly.at(i) + detectionPoly.at(i + 1)) / 2;
			}
			checkPoints.at(detectionPoly.size() - 1) = (detectionPoly.at(detectionPoly.size() - 1) + detectionPoly.at(0)) / 2;

			break;

		case TOUCH_TYPE_CENTER:

			checkPoints = { {0,0} };

			break;
		}

		Vector2 projection = { point.x,point.y };

		for (int i = 0;i < checkPoints.size();i++)
		{
			if (mag(checkPoints.at(i) + center - projection) <= checkDist)
			{
				Vector3 Pos = { checkPoints[i].x+center.x,checkPoints[i].y+center.y ,0 };
				
				
				DrawSphere(Pos, checkDist, BLUE);
				return i;
			}
		}

		return -1;
	}


//load unload
	void PolyNode::saveToFile(std::FILE* file)
	{
		if (file != nullptr)
		{
			int depth = distFromRoot();
			for (int i = 0; i < depth; i++)
				fprintf(file, "\t");

			std::fprintf(file, "%d %d %d %f %f %f %d %s\n", numberOfChildern(this),branchNumber,sides, color.x, color.y, color.z ,showFurther, name.c_str());
			for (PolyNode* child : children)
			{
				if (child != nullptr)
				{
					child->saveToFile(file);
				}
			}	
		}
	}

	void loadFromFile(std::FILE* file,PolyNode* root, PolyNode* setparent , PolyNode* current)
	{
		
		if ((file != nullptr))
		{
			int numChildren=0;
			int thisBranchNumber = 0;
			int thisSides = 0;
			char nodeName[256];
			int thisShowFurther;
			Vector3 thisColor = {0,0,0};
			
			int n = std::fscanf(file, "%d %d %d %f %f %f %d %[^\n]", &numChildren, &thisBranchNumber, &thisSides, &thisColor.x, &thisColor.y, &thisColor.z,&thisShowFurther,nodeName);
			
			if (thisSides < 4)thisSides = 4;
			
			
			if (setparent == nullptr)
			{
				PolyNode newRoot(thisSides, 0, { 0,0 },thisColor);
				*root = newRoot;

				root->name = nodeName;
				root->showFurther = thisShowFurther;
				for (int i = 0; i < numChildren; i++)
				{
					PolyNode* child = nullptr;
					loadFromFile(file,root, root, child);
				}
			}
			else
			{
				current = new PolyNode(thisSides, setparent, thisBranchNumber, thisColor);
				current->name = nodeName;
				current->showFurther = thisShowFurther;
				for (int i = 0; i < numChildren; i++)
				{
					PolyNode* child = nullptr;
					loadFromFile(file,root, current, child);
				}
			}
			
		}
		
	}

	void PolyNode::loadMesh()
	{
		PolyPrism = LoadModelFromMesh(mesh);
		PolyPrism.materials[0].shader = shader;
	}

	void PolyNode::closeAll()
	{
		for (PolyNode* child : children)
		{
			if (child != nullptr)
			{
				child->closeAll();
				UnloadModel(child->PolyPrism);
				delete child;
			}
		}
		children.clear();
	}


//helper
	int PolyNode::numberOfChildern(PolyNode* node)
	{
		int count = 0;
		for (PolyNode* child : node->children)
		{
			if (child != nullptr)
			{
				count++;
			}
		}
		return count;
	}

	PolyNode* PolyNode::findRoot()
	{
		PolyNode* current = this;
		while (current->parent != nullptr)
		{
			current = current->parent;
		}
		return current;
	}

	int PolyNode::distFromRoot()
	{
		int dist = 0;
		PolyNode* current = this;
		while (current->parent != nullptr)
		{
			current = current->parent;
			dist++;
		}
		return dist;
	}

	float PolyNode::sizeFinder()
{
	float min_size = 50;
	float max_size = 100;
	return fmax(min_size , max_size*pow(scale_factor, distFromRoot()));
}

//update
	void PolyNode::update()
	{
		Vector3 mousePos3 = screenPointToPlane(GetMousePosition());
		float minsize = fmin(screenHeight, screenWidth);

		float target = 6.0;
		int edgeNum = IsTouching(TOUCH_TYPE_EDGE, mousePos3, target);
		int centerNum = IsTouching(TOUCH_TYPE_CENTER, mousePos3, target);

		//if (IsInBounds(mousePos3))drawBounds();
		if (mode == MODE_EDIT) {
			if (edgeNum != -1)
			{
				if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
				{
					if ((parent == nullptr) || (edgeNum != 0)) {
						if (children[edgeNum] == nullptr)
							new PolyNode(4, this, edgeNum, color);
						else
							children[edgeNum] = nullptr;
					}
				}
			}
			if (centerNum != -1)
			{

				if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
				{
					sides++;
					genMesh();
					PolyPrism.meshes[0] = mesh;

					children.push_back(nullptr);
				}

				if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
					if (sides > 4)
					{
						sides--;
						genMesh();
						PolyPrism.meshes[0] = mesh;

						children.pop_back();
					}
				}
			}
		}
		
		else if (mode == MODE_VIEW) {
			if (centerNum != -1)
			{

				if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
				{
					mode = MODE_SELECTED;
					selectedTarget = this;
					
				}

			}
			if (edgeNum != -1)
			{
				if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
				{
					if ((parent == nullptr) || (edgeNum != 0)) {
						
							if(children[edgeNum] != nullptr)
								toggle(&children[edgeNum]->showFurther);
					}
				}
			}
		}

		for (PolyNode* child : children)
		{
			if (child != nullptr)
			{
				if(child->showFurther)child->update();
			}
		}
	}

	void PolyNode::Refresh()
	{
		sideLength = sizeFinder();
		genAll();
		loadMesh();


		for (PolyNode* child : children)
		{
			if (child != nullptr)
				child->Refresh();
		}
	}
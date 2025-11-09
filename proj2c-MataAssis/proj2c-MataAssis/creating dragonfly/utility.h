#pragma once
#include "Vector.h"
#include "Box.h"
#include "Object.h"

namespace df {
	// Return true if two positions intersect, else false.
	bool positionsIntersect(Vector p1, Vector p2);

	//Return true if boxes intersect
	bool boxIntersectsBox(Box A, Box B);
	
	//Convert relative bounding Box for Object to absolute world Box
	Box getWorldBox(const Object* p_o);

	//Convert relative bounding Box for Object to absolute world Box
	Box getWorldBox(const Object* p_o, Vector where);
}
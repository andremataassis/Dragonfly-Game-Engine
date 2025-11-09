#include "utility.h"
#include <cmath>

namespace df {
	bool positionsIntersect(Vector p1, Vector p2) {
		return ((abs(p1.getX() - p2.getX()) < 1.0) && (abs(p1.getY() - p2.getY()) < 1.0));
	}

	bool boxIntersectsBox(Box A, Box B) {
		float Bx1 = B.getCorner().getX();
		float Bx2 = B.getCorner().getX() + B.getHorizontal();
		float Ax1 = A.getCorner().getX();
		float Ax2 = A.getCorner().getX() + A.getHorizontal();

		//Test horizontal overlap
		bool left_side_A_in_B = Bx1 <= Ax1 && Ax1 <= Bx2;
		bool left_side_B_in_A = Ax1 <= Bx1 && Bx1 <= Ax2;
		bool x_overlap = left_side_A_in_B || left_side_B_in_A;

		float By1 = B.getCorner().getY();
		float By2 = B.getCorner().getY() + B.getVertical();
		float Ay1 = A.getCorner().getY();
		float Ay2 = A.getCorner().getY() + A.getVertical();

		//Test vertical overlap
		bool top_side_A_in_B = By1 <= Ay1 && Ay1 <= By2;
		bool top_side_B_in_A = Ay1 <= By1 && By1 <= Ay2;
		bool y_overlap = top_side_A_in_B || top_side_B_in_A;

		if (x_overlap && y_overlap) {
			return true; //Intersect
		}
		else return false; //Don't intersect
	}

	Box getWorldBox(const Object* p_o) {
		return getWorldBox(p_o, p_o->getPosition());
	}

	Box getWorldBox(const Object* p_o, Vector where) {
		Box box = p_o->getBox();
		Vector corner = box.getCorner();
		corner.setX(corner.getX() + where.getX());
		corner.setY(corner.getY() + where.getY());
		box.setCorner(corner);

		return box;
	}
}
#pragma once

namespace df {

	class Vector {
	private:
		float m_x; //Horizontal
		float m_y; //Vertical

	public:
		//Create vector with (x,y)
		Vector(float init_x, float init_y);

		//Default 2D (x,y) is (0,0)
		Vector();

		//Get/set horizontal component
		void setX(float new_x);
		float getX() const;

		//Get/set vertical component
		void setY(float new_y);
		float getY() const;

		//Set horz and vert components
		void setXY(float new_x, float new_y);

		//Return magnitude of the vector
		float getMagnitude() const;

		//Normalize vector
		void normalize();

		//Scale vector
		void scale(float s);

		//Add two Vectors, return new Vector
		Vector operator+(const Vector& other) const;

		//Check if vectors equal (if x and y components are equal)
		bool operator==(const Vector& other) const;

		//Check inequality
		bool operator!=(const Vector& other) const;
	};

} //end of namespace df
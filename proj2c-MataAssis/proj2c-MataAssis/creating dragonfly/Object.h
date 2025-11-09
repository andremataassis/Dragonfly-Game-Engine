#pragma once
#include <string>
#include "Vector.h"
#include "Event.h"
#include "Animation.h"
#include "Box.h"

namespace df {

	enum Solidness {
		HARD, //causes and impedes collisions
		SOFT, //Causes but doesn't impede collisions
		SPECTRAL, //doesn't cause collisions
	};

	class Object {
	private:
		int m_id; //game engine defined
		std::string m_type; //developer defined
		Vector m_position;
		int m_altitude; //0 to MAX (lower drawn first)

		//Kinematics support
		Vector m_direction; //direction of movement
		float m_speed; //speed of movement
		Solidness m_solidness;

		Animation m_animation;

		Box m_box; //for sprite boundaries and collisions
		bool m_draw_box; //true if you want to draw box corners
	public:
		//Construct Object. Set default parementers and add to game world (WorldManager)
		Object();

		//Destroy Object
		//remove from game world (WorldManager)
		virtual ~Object();

		//Set Object id
		void setId(int new_id);

		//Get Object id
		int getId() const;

		//Set type identifier of Object
		void setType(std::string new_type);

		//Get type identifier of Object
		std::string getType() const;

		//Set position of Object
		void setPosition(Vector new_pos);

		//Get position of Object
		Vector getPosition() const;

		//Handle event (default is to ignore everything)
		//Return 0 if ignore, else 1 if handled
		virtual int eventHandler(const Event* p_e);

		//can be overriden to allow objects to define how to draw themselves
		//Draw Object Animation
		//Return 0 if ok, else -1
		virtual int draw();

		//set altitude of object, checks for range [0,MAX_ALTITUDE]
		int setAltitude(int new_altitude);

		//Return altitude of Object
		int getAltitude() const;

		//Kinematics

		// Set speed of Object.
		void setSpeed(float speed);

		// Get speed of Object.
		float getSpeed() const;

		// Set direction of Object.
		void setDirection(Vector new_direction);

		// Get direction of Object.
		Vector getDirection() const;

		// Set direction and speed of Object.
		void setVelocity(Vector new_velocity);

		// Get velocity of Object based on direction and speed.
		Vector getVelocity() const;

		// Predict Object position based on speed and direction.
		// Return predicted position. 
		Vector predictPosition();

		//Sets object solidness, checks for consistency
		//0 if ok, else -1
		int setSolidness(Solidness new_solid);

		//Returns object solidness
		Solidness getSolidness() const;

		//True if HARD or SOFT, else false.
		bool isSolid() const;

		//Animation

		//Set sprite for this Object to animate
		//0 if ok, -1 if not
		int setSprite(std::string sprite_label);

		//Set Animation for this Object to a new one
		//Set bounding box to size of associated sprite
		void setAnimation(Animation new_animation);

		//Get Animation for this Object
		Animation getAnimation() const;

		//Set Object's bounding box
		void setBox(Box new_box);

		//Get Object's bounding box
		Box getBox() const;

		//Whether the collision box will be drawn when this object is draw
		void setDrawBox(bool new_draw_box = true);
	};
}//end namespace df
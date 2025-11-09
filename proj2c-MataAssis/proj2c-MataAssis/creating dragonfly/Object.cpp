#include "Object.h"
#include "WorldManager.h"
#include "ResourceManager.h"
#include "DisplayManager.h"
#include "LogManager.h"
#include "utility.h"

namespace df {
	
	Object::Object() {
		static int next_id = 0;
		m_id = next_id++;
		m_type = "";
		m_position = Vector(); //default (0,0)
		m_altitude = MAX_ALTITUDE / 2;
		m_solidness = HARD;

		m_speed = 0;
		m_direction = Vector(0, 0);

		m_box = Box(Vector(-0.5, -0.5), 0.99, 0.99); //default is unit box

		//add self to game world
		WM.insertObject(this);
	}

	Object::~Object() {
		WM.removeObject(this);
	}

	void Object::setId(int new_id) {
		m_id = new_id;
	}

	int Object::getId() const {
		return m_id;
	}

	void Object::setType(std::string new_type) {
		m_type = new_type;
	}

	std::string Object::getType() const {
		return m_type;
	}

	void Object::setPosition(Vector new_pos) {
		m_position = new_pos;
	}

	Vector Object::getPosition() const {
		return m_position;
	}

	int Object::eventHandler(const Event* p_e) {
		return 0;
	}

	int Object::setAltitude(int new_altitude) {
		if (new_altitude > MAX_ALTITUDE) {
			return -1;
		}
		else {
			m_altitude = new_altitude;
			return 0;
		}
	}

	int Object::getAltitude() const {
		return m_altitude;
	}

	int Object::draw() {
		Vector pos = getPosition();
		
		//Draw box corners (if applicable)
		if (m_draw_box) {
			int return_int = m_animation.draw(pos);
			Box box = getWorldBox(this);
			DM.drawCh(box.getCorner(), '+', RED);
			DM.drawCh(box.getCorner() + Vector(box.getHorizontal(), box.getVertical()), '+', RED);
			DM.drawCh(box.getCorner() + Vector(0, box.getVertical()), '+', RED);
			DM.drawCh(box.getCorner() + Vector(box.getHorizontal(), 0), '+', RED);
			return return_int;
		}

		return m_animation.draw(pos);
	}

	//Kinematics

	void Object::setSpeed(float speed) {
		m_speed = speed;
	}

	float Object::getSpeed() const {
		return m_speed;
	}

	void Object::setDirection(Vector new_direction) {
		m_direction = new_direction;
	}

	Vector Object::getDirection() const {
		return m_direction;
	}

	void Object::setVelocity(Vector new_velocity) {
		m_speed = new_velocity.getMagnitude();
		new_velocity.normalize();
		m_direction = new_velocity;
	}

	Vector Object::getVelocity() const {
		Vector velocity;
		velocity = m_direction;
		velocity.scale(m_speed);
		return velocity;
	}
 
	Vector Object::predictPosition() {
		Vector new_pos = m_position + getVelocity();
		return new_pos;
	}

	int Object::setSolidness(Solidness new_solid) {
		if (new_solid == HARD || new_solid == SOFT || new_solid == SPECTRAL) {
			m_solidness = new_solid;
			return 0;
		}
		return -1;
	}

	Solidness Object::getSolidness() const {
		return m_solidness;
	}

	bool Object::isSolid() const {
		return (m_solidness == HARD || m_solidness == SOFT);
	}

	int Object::setSprite(std::string sprite_label) {
		Sprite* p_sprite = RM.getSprite(sprite_label);
		if (p_sprite == NULL) {
			return -1; //error
		}

		m_animation.setSprite(p_sprite);
		setBox(m_animation.getBox());

		return 0;
	}

	void Object::setAnimation(Animation new_animation) {
		m_animation = new_animation;
		setBox(m_animation.getBox());
	}

	Animation Object::getAnimation() const {
		return m_animation;
	}

	void Object::setBox(Box new_box) {
		m_box = new_box;
	}

	Box Object::getBox() const {
		return m_box;
	}

	void Object::setDrawBox(bool new_draw_box) {
		m_draw_box = new_draw_box;
	}
} //end of namespace df
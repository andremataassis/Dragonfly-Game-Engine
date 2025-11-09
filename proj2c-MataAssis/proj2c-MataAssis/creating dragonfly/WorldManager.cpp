#include "WorldManager.h"
#include "LogManager.h"
#include "utility.h"
#include "EventCollision.h"
#include "EventOut.h"
#include "DisplayManager.h"

namespace df {

	WorldManager::WorldManager() {
		setType("WorldManager");
		m_updates.clear();
		m_deletions.clear();
	}

	WorldManager& WorldManager::getInstance() {
		static WorldManager singleton;
		return singleton;
	}

	int WorldManager::startUp() {
		m_updates.clear();
		m_deletions.clear();

		LM.writeLog("WorldManager::startUp() - WM was started up");
		return Manager::startUp();
	}

	void WorldManager::shutDown() {
		ObjectList ol = m_updates;   // Copy list so can delete during iteration.

		for (int i = 0; i < ol.getCount(); i++) {
			delete ol[i];
		}

		Manager::shutDown();
		LM.writeLog("WorldManager::shutDown() - WM was shut down");
	}

	int WorldManager::insertObject(Object* p_o) {
		return m_updates.insert(p_o);
	}

	int WorldManager::removeObject(Object* p_o) {
		return m_updates.remove(p_o);
	}

	ObjectList WorldManager::getAllObjects() const {
		return m_updates;
	}

	ObjectList WorldManager::objectsOfType(std::string type) {
		ObjectList list;
		for (int i = 0; i < m_updates.getCount(); i++) {
			if (m_updates[i]->getType() == type) {
				list.insert(m_updates[i]);
			}
		}

		return list;
	}

	void WorldManager::update() {
		for (int i = 0; i < m_updates.getCount(); i++) {
			//Add velocity to position
			Vector new_pos = m_updates[i]->predictPosition();

			//If Object should change position, then move
			if (new_pos != m_updates[i]->getPosition()) {
				moveObject(m_updates[i], new_pos);
			}
		}

		//Delete objects marked for deletion
		for (int i = 0; i < m_deletions.getCount(); i++) {
			Object* ptr = m_deletions[i];
			delete ptr;
		}
		m_deletions.clear();
	}

	int WorldManager::markForDelete(Object* p_o) {
		for (int i = 0; i < m_deletions.getCount(); i++) {
			if (m_deletions[i] == p_o) {
				return 0; //already marked and added
			}
		}
		return m_deletions.insert(p_o); //not marked, so add
	}

	void WorldManager::draw() {
		for (int alt = 0; alt <= MAX_ALTITUDE; alt++) {
			for (int i = 0; i < m_updates.getCount(); i++) {
				if(m_updates[i]->getAltitude() == alt)
					m_updates[i]->draw();
			}
		}
	}

	//Collisions and movement

	int WorldManager::moveObject(Object* p_o, Vector where) {
		if (p_o->isSolid()) {
			ObjectList list = getCollisions(p_o, where);
			if (!list.isEmpty()) {
				bool do_move = true; //assume can move

				//iterate over list
				for (int i = 0; i < list.getCount(); i++) {
					Object* p_temp_o = list[i];
					
					//Create collision event
					EventCollision e(p_o, p_temp_o, where);

					//Send to both objects
					p_o->eventHandler(&e);
					p_temp_o->eventHandler(&e);

					//If both HARD, then cannot move
					if (p_o->getSolidness() == HARD &&
						p_temp_o->getSolidness() == HARD) {
						do_move = false;
					}
				} //end for

				if (do_move == false) {
					return -1; //movement not allowed
				}
			}
		} //Object isn't solid

		//Save previous position to check if we're moving out of bounds
		Vector previous_pos = p_o->getPosition();

		//Move object if made it to this point
		p_o->setPosition(where);

		//send out of bounds event if object just moved out of bounds
		if (isOutOfGameWorld(previous_pos) == false &&
			isOutOfGameWorld(p_o->getPosition()) == true) {
			EventOut ov;
			p_o->eventHandler(&ov);
		}

		//Return success
		return 0;
	}

	bool WorldManager::isOutOfGameWorld(Vector pos) {
		int x_max = DM.getHorizontal();
		int y_max = DM.getVertical();
		bool x_check = (pos.getX() > x_max || pos.getX() < 0);
		bool y_check = (pos.getY() > y_max || pos.getY() < 0);
		return x_check || y_check;
	}

	ObjectList WorldManager::getCollisions(const Object* p_o, Vector where) {
		ObjectList collision_list;
		//World position bounding box for object at where
		Box b = getWorldBox(p_o, where);

		for (int i = 0; i < m_updates.getCount(); i++) {
			Object* p_temp_o = m_updates[i];
			
			//World position bounding box for other object
			Box b_temp = getWorldBox(p_temp_o);

			if (p_temp_o != p_o) { //do not consider self
				if (boxIntersectsBox(b, b_temp) &&
					p_temp_o -> isSolid()) { 
					collision_list.insert(p_temp_o);
				}
			}
		}

		return collision_list;
	}
}//end of namespace df
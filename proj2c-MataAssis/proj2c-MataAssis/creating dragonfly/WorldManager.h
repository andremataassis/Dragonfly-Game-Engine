#pragma once
#include "Manager.h"
#include "ObjectList.h"

#define WM df::WorldManager::getInstance()

namespace df {

	const int MAX_ALTITUDE = 4;

	class WorldManager : public Manager {

	private:
		WorldManager();                       // Private (a singleton).
		WorldManager(WorldManager const&);   // No assignment.
		void operator=(WorldManager const&);  // No copying.
		ObjectList m_updates;           // List of all Objects in world to update.
		ObjectList m_deletions;         // List of all Objects in world to delete.

	public:
		// Get the one and only instance of the WorldManager.
		static WorldManager& getInstance();

		// Startup game world (initialize everything to empty).
		// Return 0.
		int startUp();

		// Shutdown game world (delete all game world Objects).
		void shutDown();

		// Add Object to world. Return 0 if ok, else -1.
		int insertObject(Object* p_o);

		// Remove Object from world. Return 0 if ok, else -1.
		int removeObject(Object* p_o);

		// Return list of all Objects in world.
		ObjectList getAllObjects() const;

		//Return list of all objects in world matching type
		ObjectList objectsOfType(std::string type);

		// Update world.
		// Delete Objects marked for deletion.
		void update();

		// Indicate object is to be deleted at end of current game update.
		// Return 0 if ok, else -1.
		int markForDelete(Object* p_o);

		// iterates through all game objects, calling an Object’s draw() method each iteration
		void draw();

		// Move Object.
		// If no collision with solid, move ok else don't move.
		// If p_o is Spectral, move ok.
		// Return 0 if move ok, else -1 if collision with solid.
		int moveObject(Object* p_o, Vector where);

		// Return list of Objects collided with at position `where'.
		// Collisions only with solid Objects.
		// Does not consider if p_o is solid or not.
		ObjectList getCollisions(const Object* p_o, Vector where);

		//Returns true if the given pos is outside the game world
		bool isOutOfGameWorld(Vector pos);
	};
}//end of namespace df
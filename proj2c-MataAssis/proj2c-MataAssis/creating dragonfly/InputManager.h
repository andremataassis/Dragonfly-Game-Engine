#pragma once
#include "Manager.h"

// Two-letter acronym for easier access to manager.
#define IM df::InputManager::getInstance()

namespace df {
	class InputManager : public Manager {
	private:
		InputManager();
		InputManager(InputManager const&);
		void operator =(InputManager const&);

	public:
		//get the one and only instance of the input manager
		static InputManager& getInstance();

		//get window ready to capture input
		//return 0 if ok, else -1
		int startUp();
		
		//revert back to normal window mode
		void shutDown();

		//get input from the keyboard and mouse
		//pass event along to all Objects
		void getInput() const;
	};
}
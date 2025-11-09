#pragma once
#include "Manager.h"

//For easy access
#define GM df::GameManager::getInstance()

namespace df {
	//default frame time (how long a game loop is) in milliseconds (33ms == 30 f/s)
	const int FRAME_TIME_DEFAULT = 33;

	class GameManager : public Manager {
	private:
		GameManager(); // Private (a singleton)
		GameManager(GameManager const&); // No copying
		void operator=(GameManager const&); // No assignment
		bool game_over; // If true, then game loop should stop
		int frame_time; // Target time per game loop (in milliseconds)

	public:
		// Get the singleton instance of the GameManager
		static GameManager& getInstance();

		// Startup all GameManager services
		int startUp();

		// Shut down GameManager services
		void shutDown();

		// Run game loop
		void run();

		// Allows the game loop to be run for a specific amount of times, returns how long it ran for
		// Added entirely for the purpose of testing
		// Identical to run(), returns ms the run took
		long int testRun(int loops);

		// Set game over status to indicated value
		// If true (the default), will stop game loop
		void setGameOver(bool game_over = true);

		// Get game over status
		bool getGameOver() const;

		// Return frame time
		// Frame time is target time for game loop, in milliseconds
		int getFrameTime() const;
	};
}//end namespace df
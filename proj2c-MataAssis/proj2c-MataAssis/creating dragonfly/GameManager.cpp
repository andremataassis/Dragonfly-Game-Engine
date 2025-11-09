#include "GameManager.h"
#include "LogManager.h"
#include "Clock.h"
#include "EventStep.h"
#include "ObjectList.h"
#include "Object.h"
#include "WorldManager.h"
#include "DisplayManager.h"
#include "InputManager.h"
#include "ResourceManager.h"
#include <Windows.h>

namespace df {
	GameManager& GameManager::getInstance() {
		static GameManager singleton;
		return singleton;
	}

	GameManager::GameManager() {
		game_over = false;
		frame_time = FRAME_TIME_DEFAULT;
		Manager::setType("GameManager");
	}

	int GameManager::startUp() {
		LM.startUp();
		WM.startUp();
		DM.startUp();
		IM.startUp();
		RM.startUp();
		timeBeginPeriod(1); //because we're developping on Windows
		GM.setGameOver(false);
		LM.writeLog("GameManager::startUp() - GM was started up");
		return Manager::startUp();
	}

	void GameManager::shutDown() {
		WM.shutDown();
		IM.shutDown();
		DM.shutDown();
		RM.shutDown();
		LM.shutDown();
		setGameOver();
		timeEndPeriod(1); //because we're developping on Windows
		Manager::shutDown();
		LM.writeLog("GameManager::shutDown() - GM was shut down");
	}

	void GameManager::setGameOver(bool game_over) {
		this->game_over = game_over;
	}

	void GameManager::run() {
		Clock clock;
		static int step = 0; //keeps track of how many steps since game begun
		while (game_over == false) {
			clock.delta();
			//The game loop
			EventStep s(step++);
			onEvent(&s);
			IM.getInput();
			WM.update();
			WM.draw();
			DM.swapBuffers();
			//---------------
			long int loop_time = clock.split();
			if (loop_time > frame_time) {
				LM.writeLog("GameManager::run() - Game loop taking longer than target time!");
			}
			else {
				clock.sleep(frame_time - loop_time);
			}
		}
		step = 0; //step gets reset when game over
	}

	long int GameManager::testRun(int loops) {
		Clock clock;
		Clock totalClock;
		totalClock.delta();
		int loopsRan = 0;
		static int step = 0;
		while (game_over == false) {
			clock.delta();
			//The game loop
			EventStep s(step++);
			onEvent(&s);
			IM.getInput();
			WM.update();
			WM.draw();
			DM.swapBuffers();
			//---------------
			long int loop_time = clock.split();
			if (loop_time > frame_time) {
				LM.writeLog("GameManager::testRun() - Game loop taking longer than target time!");
			}
			else {
				clock.sleep(frame_time - loop_time);
			}
			//Keep track of how many loops ran -- setGameOver() if we're done
			loopsRan++;
			LM.writeLog("GameManager::testRun() - Loop Number %d: took %d ms and slept for %d ms", loopsRan, loop_time, (frame_time - loop_time));
			if (loopsRan == loops) {
				setGameOver();
			}
		}
		step = 0;
		LM.writeLog("Game loop ended");
		return totalClock.split();
	}

	bool GameManager::getGameOver() const {
		return game_over;
	}

	int GameManager::getFrameTime() const {
		return frame_time;
	}
}//end namespace df
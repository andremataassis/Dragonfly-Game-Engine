#pragma once
#include "Event.h"
#include <string>

namespace df {
	const std::string STEP_EVENT = "df::step";

	class EventStep : public Event {
	private:
		int m_step_count; // Iteration number of game loop.

	public:
		//default constructor
		EventStep();

		//constructor with initial step count
		EventStep(int init_step_count);
		
		//set step count
		void setStepCount(int new_step_count);

		//get step count
		int getStepCount() const;
	};
}
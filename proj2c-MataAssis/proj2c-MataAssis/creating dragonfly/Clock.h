#pragma once

namespace df {

	class Clock {
	private:
		long int m_previous_time; //Previous time delta() called (in milliseconds)

	public:
		//Sets the previous time to current time
		Clock();

		//Return time elapsed since delta() was last called, returns -1 if error
		//Resets previous time
		//Units in milliseconds
		long int delta();

		//Return time elapsed since delta() was last called, -1 if error
		//Does not reset previous time
		//Units in milliseconds
		long int split() const;

		//Will sleep for sleepTime using Windows' Sleep()
		//Won't do sleep if sleepTime is negative as a safeguard
		//sleepTime is in milliseconds
		void sleep(long int sleepTime) const;
	};
} //end namespace df
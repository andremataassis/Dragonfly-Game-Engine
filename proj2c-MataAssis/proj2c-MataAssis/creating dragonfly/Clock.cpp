#include "Clock.h"
#include <Windows.h>

namespace df {
	Clock::Clock() {
		//get current time
		SYSTEMTIME time;
		GetSystemTime(&time);

		//convert to milliseconds
		long int time_milliseconds = (time.wMinute * 60 * 1000) + (time.wSecond * 1000) + (time.wMilliseconds);

		//set previous time to current time in milliseconds
		m_previous_time = time_milliseconds;
	}

	long int Clock::delta() {
		//get current time
		SYSTEMTIME time;
		GetSystemTime(&time);

		//convert to milliseconds
		long int currentTime_milliseconds = (time.wMinute * 60 * 1000) + (time.wSecond * 1000) + (time.wMilliseconds);

		//store previous time
		long int prevTime_milliseconds = m_previous_time;

		//set previous time to current time
		m_previous_time = currentTime_milliseconds;

		//return difference
		return currentTime_milliseconds - prevTime_milliseconds;
	}

	long int Clock::split() const {
		//get current time
		SYSTEMTIME time;
		GetSystemTime(&time);

		//convert to milliseconds
		long int currentTime_milliseconds = (time.wMinute * 60 * 1000) + (time.wSecond * 1000) + (time.wMilliseconds);

		//return difference
		return currentTime_milliseconds - m_previous_time;
	}

	void Clock::sleep(long int sleepTime) const {
		if (sleepTime >= 0) {
			Sleep(sleepTime);
		}
	}
}//end namespace df
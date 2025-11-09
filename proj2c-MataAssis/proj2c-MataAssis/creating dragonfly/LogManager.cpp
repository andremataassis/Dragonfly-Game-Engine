// System includes.
#include <stdio.h>
#include <fstream>
#include <cstdarg>
// Engine includes.
#include "LogManager.h"

namespace df {
	LogManager::LogManager() {
		m_do_flush = false;
		m_p_f = NULL;
		setType("LogManager");
	}

	LogManager::~LogManager() {
		shutDown();
	}

	LogManager& LogManager::getInstance() {
		static LogManager singleton;
		return singleton;
	}

	int LogManager::startUp() {
		m_p_f = fopen(LOGFILE_NAME.c_str(), "w"); //open for writing
		if (m_p_f == NULL) {
			return -1; //failure to open file
		}

		writeLog("LogManager::startUp() - LM was started");
		return Manager::startUp(); //we're done, use Manager's startUp() to mark as started and return 0
	}

	void LogManager::shutDown() {
		writeLog("LogManager::shutDown() - LM was shutdown");
		if (m_p_f) {
			fclose(m_p_f);
			m_p_f = nullptr;
		}
		Manager::shutDown(); // mark as stopped
	}

	void LogManager::setFlush(bool do_flush) {
		m_do_flush = do_flush;
		if (m_do_flush) {
			writeLog("LogManager::setFlush() - Flush turned on.");
		}
		else {
			writeLog("LogManager::setFlush() - Flush turned off.");
		}
	}

	int LogManager::writeLog(const char* fmt, ...) const {
		//check that file is open
		if (m_p_f == nullptr) {
			return -1;
		}

		char buffer[2048];
		va_list args;

		va_start(args, fmt); //initialize
		int bytes = vsnprintf(buffer, sizeof(buffer), fmt, args); //format into buffer
		va_end(args); //clean up

		//check bytes for potential formatting error
		if (bytes < 0) {
			return -1;
		}

		int bytesWritten = fprintf(m_p_f, "%s\n", buffer);
		
		//flush if set flush is on
		if (m_do_flush) {
			fflush(m_p_f);
		}

		return bytesWritten;
	}
} //end of namespace df
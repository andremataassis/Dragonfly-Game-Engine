#ifndef __LOG_MANAGER_H__
#define __LOG_MANAGER_H__

// System includes.
#include <stdio.h>
// Engine includes.
#include "Manager.h"
#pragma once

// Two-letter acronym for easier access to manager.
#define LM df::LogManager::getInstance()

namespace df {
	
	const std::string LOGFILE_NAME = "dragonfly.log";

	class LogManager : public Manager {
	private:
		LogManager(); //private since this is a singleton

		LogManager(LogManager const&); //Don't allow copy
		void operator=(LogManager const&); //Don't allow assignment

		bool m_do_flush; //True if flush to disk after each write

		FILE* m_p_f;

	public:
		//if logfile is open, close it
		~LogManager();

		//Get the one and only instance of LogManager
		static LogManager &getInstance();

		//Start up the LogManager (open logfile "dragonfly.log")
		int startUp();

		//Shutdown the LogManager (close log file)
		void shutDown();

		//Set flush of logfile after each write
		void setFlush(bool do_flush = true);

		// Write to logfile, supports printf() formatting of strings
		// Return number of bytes written, -1 if error
		int writeLog(const char* fmt, ...) const;
	};

} //end of namespace df

#endif // __LOG_MANAGER_H__
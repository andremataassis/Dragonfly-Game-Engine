// System includes.
#include <stdio.h>
// Engine includes.
#include "Manager.h"
#include "EventStep.h"
#include "ObjectList.h"
#include "WorldManager.h"

namespace df {
	
	Manager::Manager() {
		m_type = "";
		m_is_started = false;
	}

	Manager::~Manager() {
		//as this is a "default" manager, nothing to put here
	}

	void Manager::setType(std::string type) {
		m_type = type;
	}

	std::string Manager::getType() const {
		return m_type;
	}

	int Manager::startUp() {
		m_is_started = true;
		return 0;
	}

	void Manager::shutDown() {
		m_is_started = false;
	}

	bool Manager::isStarted() const {
		return m_is_started;
	}

	int Manager::onEvent(const Event* p_event) const {
		int count = 0;
		
		ObjectList wo = WM.getAllObjects();
		for (int i = 0; i < wo.getCount(); i++) {
			wo[i]->eventHandler(p_event);
			count++;
		}

		return count;
	}

} //end namespace df
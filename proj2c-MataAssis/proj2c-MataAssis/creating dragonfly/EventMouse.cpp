#include "EventMouse.h"

#define MAP_KEY(A, B) case sf::Mouse::Button::A: return Button::B;

namespace df {
	EventMouse::EventMouse() {
		setType(MOUSE_EVENT);
		mouse_action = UNDEFINED_MOUSE_ACTION;
		mouse_button = Mouse::UNDEFINED_MOUSE_BUTTON;
		mouse_xy = Vector();
	}

	void EventMouse::setMouseAction(EventMouseAction new_mouse_action) {
		mouse_action = new_mouse_action;
	}

	EventMouseAction EventMouse::getMouseAction() const {
		return mouse_action;
	}

	void EventMouse::setMouseButton(Mouse::Button new_mouse_button) {
		mouse_button = new_mouse_button;
	}

	Mouse::Button EventMouse::getMouseButton() const {
		return mouse_button;
	}

	void EventMouse::setMousePosition(Vector new_mouse_xy) {
		mouse_xy = new_mouse_xy;
	}

	Vector EventMouse::getMousePosition() const {
		return mouse_xy;
	}

	Mouse::Button Mouse::convertFromSFML(sf::Mouse::Button button) {
		switch (button) {
			MAP_KEY(Left, LEFT); MAP_KEY(Right, RIGHT);
			MAP_KEY(Middle, MIDDLE);
		}
	}
}
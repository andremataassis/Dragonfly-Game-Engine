#include "EventKeyboard.h"

//Macro for mapping SFML keys to DF keys
//credit to PLA Max Allen
#define MAP_KEY1(A) case sf::Keyboard::Key::A: return Keyboard::A;

//Same as above, for when sf::A != df::B
#define MAP_KEY2(A, B) case sf::Keyboard::Key::A: return Keyboard::B;

namespace df {
	EventKeyboard::EventKeyboard() {
		setType(KEYBOARD_EVENT);
		key_val = Keyboard::UNDEFINED_KEY;
		keyboard_action = UNDEFINED_KEYBOARD_ACTION;
	}

	void EventKeyboard::setKey(Keyboard::Key new_key) {
		key_val = new_key;
	}

	Keyboard::Key EventKeyboard::getKey() const {
		return key_val;
	}

	void EventKeyboard::setKeyboardAction(EventKeyboardAction new_action) {
		keyboard_action = new_action;
	}

	EventKeyboardAction EventKeyboard::getKeyboardAction() const {
		return keyboard_action;
	}

	Keyboard::Key Keyboard::convertFromSFML(sf::Keyboard::Key key) {
		switch (key) {
			MAP_KEY1(A); MAP_KEY1(B); MAP_KEY1(C); MAP_KEY1(D);
			MAP_KEY1(E); MAP_KEY1(F); MAP_KEY1(G); MAP_KEY1(H);
			MAP_KEY1(I); MAP_KEY1(J); MAP_KEY1(K); MAP_KEY1(L);
			MAP_KEY1(M); MAP_KEY1(N); MAP_KEY1(O); MAP_KEY1(P);
			MAP_KEY1(Q); MAP_KEY1(R); MAP_KEY1(S); MAP_KEY1(T);
			MAP_KEY1(U); MAP_KEY1(V); MAP_KEY1(W); MAP_KEY1(X);
			MAP_KEY1(Y); MAP_KEY1(Z);

			MAP_KEY1(F1); MAP_KEY1(F2); MAP_KEY1(F3); MAP_KEY1(F4);
			MAP_KEY1(F5); MAP_KEY1(F6); MAP_KEY1(F7); MAP_KEY1(F8);
			MAP_KEY1(F9); MAP_KEY1(F10); MAP_KEY1(F11); MAP_KEY1(F12);

			MAP_KEY2(Num0, NUM0); MAP_KEY2(Num1, NUM1);
			MAP_KEY2(Num2, NUM2); MAP_KEY2(Num3, NUM3);
			MAP_KEY2(Num4, NUM4); MAP_KEY2(Num5, NUM5);
			MAP_KEY2(Num6, NUM6); MAP_KEY2(Num7, NUM7);
			MAP_KEY2(Num8, NUM8); MAP_KEY2(Num9, NUM9);

			MAP_KEY2(Space, SPACE); MAP_KEY2(Enter, RETURN);
			MAP_KEY2(Escape, ESCAPE); MAP_KEY2(Tab, TAB);
			MAP_KEY2(Left, LEFTARROW); MAP_KEY2(Right, RIGHTARROW);
			MAP_KEY2(Up, UPARROW); MAP_KEY2(Down, DOWNARROW);
			MAP_KEY2(Pause, PAUSE); MAP_KEY2(Subtract, MINUS);
			MAP_KEY2(Add, PLUS); MAP_KEY2(Grave, TILDE);
			MAP_KEY2(Period, PERIOD); MAP_KEY2(Comma, COMMA);
			MAP_KEY2(Slash, SLASH); 
			
			MAP_KEY2(LControl, LEFTCONTROL); MAP_KEY2(RControl, RIGHTCONTROL);
			MAP_KEY2(LShift, LEFTSHIFT); MAP_KEY2(RShift, RIGHTSHIFT);
		}
	}
}
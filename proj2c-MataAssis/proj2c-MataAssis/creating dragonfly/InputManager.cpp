#include "InputManager.h"
#include "DisplayManager.h"
#include "LogManager.h"
#include "Manager.h"
#include "EventKeyboard.h"
#include "EventMouse.h"
#include "GameManager.h"

//macros used in getInput() for check if a key is pressed down
#define IS_KEY_PRESSED1(A) if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) { \
	EventKeyboard df_e; \
	df_e.setKeyboardAction(KEY_DOWN); \
	df_e.setKey(Keyboard::A); \
	onEvent(&df_e); \
	}

#define IS_KEY_PRESSED2(A, B) if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) { \
	EventKeyboard df_e; \
	df_e.setKeyboardAction(KEY_DOWN); \
	df_e.setKey(Keyboard::B); \
	onEvent(&df_e); \
	}

//macros used in getInput() for check if a button is pressed down
#define IS_BUTTON_PRESSED(A, B) if (sf::Mouse::isButtonPressed(sf::Mouse::Button::A)) { \
	EventMouse df_e; \
	df_e.setMouseAction(DOWN); \
	df_e.setMouseButton(Mouse::B); \
	onEvent(&df_e); \
	}

namespace df {
	InputManager::InputManager() {

	}
	
	InputManager& InputManager::getInstance() {
		static InputManager singleton;
		return singleton;
	}

	int InputManager::startUp() {
		if (DM.isStarted() == false) {
			return -1;
		}

		sf::RenderWindow* window = DM.getWindow();

		window->setKeyRepeatEnabled(false);

		LM.writeLog("InputManager::startUp() - IM was started up");
		return Manager::startUp();
	}

	void InputManager::shutDown() {
		sf::RenderWindow* window = DM.getWindow();

		window->setKeyRepeatEnabled(true);

		Manager::shutDown();
		LM.writeLog("InputManager::shutDown() - IM was shut down");
	}

	void InputManager::getInput() const {
		sf::RenderWindow* window = DM.getWindow();
		//Go through our SFML input events
		while (const std::optional<sf::Event> p_event = window->pollEvent()) {
			//Get event
			sf::Event sf_e = p_event.value();
			
			//Window was closed
			if (p_event->is<sf::Event::Closed>())
			{
				//Tell game manager to shut down game
				GM.setGameOver();
			}

			// Key was pressed.
			if (p_event->is<sf::Event::KeyPressed>()) {
				//set up as key pressed event
				sf::Event::KeyPressed* p_kb_event = reinterpret_cast<sf::Event::KeyPressed*> (&sf_e);

				//Get SFML keyboard code
				sf::Keyboard::Key sf_key;
				sf_key = p_kb_event->code;

				//Convert it to df keyboard code
				Keyboard::Key df_key = Keyboard::convertFromSFML(sf_key);

				//Set up and send out the event
				EventKeyboard df_e;
				df_e.setKey(df_key);
				df_e.setKeyboardAction(KEY_PRESSED);
				onEvent(&df_e);
			}

			//Key was released.
			else if(p_event->is<sf::Event::KeyReleased>()){
				//set up as key released event
				sf::Event::KeyReleased* p_kb_event = reinterpret_cast<sf::Event::KeyReleased*> (&sf_e);

				//Get SFML keyboard code
				sf::Keyboard::Key sf_key;
				sf_key = p_kb_event->code;

				//Convert it to df keyboard code
				Keyboard::Key df_key = Keyboard::convertFromSFML(sf_key);

				//Set up and send out the event
				EventKeyboard df_e;
				df_e.setKey(df_key);
				df_e.setKeyboardAction(KEY_RELEASED);
				onEvent(&df_e);
			}

			//Mouse moved.
			else if (p_event->is<sf::Event::MouseMoved>()) {
				//set up as mouse moved event
				sf::Event::MouseMoved* p_mse_event = reinterpret_cast<sf::Event::MouseMoved*> (&sf_e);

				//get pixel location
				sf::Vector2i sf_pixel_pos = p_mse_event->position;

				//convert to df spaces
				Vector df_pixel_pos(sf_pixel_pos.x, sf_pixel_pos.y);
				Vector df_spaces_pos = pixelsToSpaces(df_pixel_pos);
				EventMouse df_e;
				df_e.setMouseAction(MOVED);
				df_e.setMousePosition(df_spaces_pos);
				onEvent(&df_e);
			}

			else if (p_event->is<sf::Event::MouseButtonPressed>()) {
				//set up as mouse button pressed event
				sf::Event::MouseButtonPressed* p_mse_event = reinterpret_cast<sf::Event::MouseButtonPressed*> (&sf_e);

				//Get SFML button code
				sf::Mouse::Button sf_button;
				sf_button = p_mse_event->button;

				//Convert it to df keyboard code
				Mouse::Button df_button = Mouse::convertFromSFML(sf_button);

				//Set up and send out the event
				EventMouse df_e;
				df_e.setMouseButton(df_button);
				df_e.setMouseAction(CLICKED);
				onEvent(&df_e);
			}

			else if (p_event->is<sf::Event::MouseButtonReleased>()) {
				//set up as mouse button pressed event
				sf::Event::MouseButtonReleased* p_mse_event = reinterpret_cast<sf::Event::MouseButtonReleased*> (&sf_e);

				//Get SFML button code
				sf::Mouse::Button sf_button;
				sf_button = p_mse_event->button;

				//Convert it to df keyboard code
				Mouse::Button df_button = Mouse::convertFromSFML(sf_button);

				//Set up and send out the event
				EventMouse df_e;
				df_e.setMouseButton(df_button);
				df_e.setMouseAction(RELEASED);
				onEvent(&df_e);
			}
		}
		//Check if keys are down
		IS_KEY_PRESSED1(A); IS_KEY_PRESSED1(B); IS_KEY_PRESSED1(C); IS_KEY_PRESSED1(D);
		IS_KEY_PRESSED1(E); IS_KEY_PRESSED1(F); IS_KEY_PRESSED1(G); IS_KEY_PRESSED1(H);
		IS_KEY_PRESSED1(I); IS_KEY_PRESSED1(J); IS_KEY_PRESSED1(K); IS_KEY_PRESSED1(L);
		IS_KEY_PRESSED1(M); IS_KEY_PRESSED1(N); IS_KEY_PRESSED1(O); IS_KEY_PRESSED1(P);
		IS_KEY_PRESSED1(Q); IS_KEY_PRESSED1(R); IS_KEY_PRESSED1(S); IS_KEY_PRESSED1(T);
		IS_KEY_PRESSED1(U); IS_KEY_PRESSED1(V); IS_KEY_PRESSED1(W); IS_KEY_PRESSED1(X);
		IS_KEY_PRESSED1(Y); IS_KEY_PRESSED1(Z);

		IS_KEY_PRESSED1(F1); IS_KEY_PRESSED1(F2); IS_KEY_PRESSED1(F3); IS_KEY_PRESSED1(F4);
		IS_KEY_PRESSED1(F5); IS_KEY_PRESSED1(F6); IS_KEY_PRESSED1(F7); IS_KEY_PRESSED1(F8);
		IS_KEY_PRESSED1(F9); IS_KEY_PRESSED1(F10); IS_KEY_PRESSED1(F11); IS_KEY_PRESSED1(F12);

		IS_KEY_PRESSED2(Num0, NUM0); IS_KEY_PRESSED2(Num1, NUM1);
		IS_KEY_PRESSED2(Num2, NUM2); IS_KEY_PRESSED2(Num3, NUM3);
		IS_KEY_PRESSED2(Num4, NUM4); IS_KEY_PRESSED2(Num5, NUM5);
		IS_KEY_PRESSED2(Num6, NUM6); IS_KEY_PRESSED2(Num7, NUM7);
		IS_KEY_PRESSED2(Num8, NUM8); IS_KEY_PRESSED2(Num9, NUM9);

		IS_KEY_PRESSED2(Space, SPACE); IS_KEY_PRESSED2(Enter, RETURN);
		IS_KEY_PRESSED2(Escape, ESCAPE); IS_KEY_PRESSED2(Tab, TAB);
		IS_KEY_PRESSED2(Left, LEFTARROW); IS_KEY_PRESSED2(Right, RIGHTARROW);
		IS_KEY_PRESSED2(Up, UPARROW); IS_KEY_PRESSED2(Down, DOWNARROW);
		IS_KEY_PRESSED2(Pause, PAUSE); IS_KEY_PRESSED2(Subtract, MINUS);
		IS_KEY_PRESSED2(Add, PLUS); IS_KEY_PRESSED2(Grave, TILDE);
		IS_KEY_PRESSED2(Period, PERIOD); IS_KEY_PRESSED2(Comma, COMMA);
		IS_KEY_PRESSED2(Slash, SLASH);

		//Check if mouse buttons are down
		IS_KEY_PRESSED2(LControl, LEFTCONTROL); IS_KEY_PRESSED2(RControl, RIGHTCONTROL);
		IS_KEY_PRESSED2(LShift, LEFTSHIFT); IS_KEY_PRESSED2(RShift, RIGHTSHIFT);

		IS_BUTTON_PRESSED(Left, LEFT); IS_BUTTON_PRESSED(Right, RIGHT);
		IS_BUTTON_PRESSED(Middle, MIDDLE);
	}
}
#include "DisplayManager.h"
#include "LogManager.h"


namespace df {
	DisplayManager::DisplayManager() {
		setType("DisplayManager");
		
		//set attributes
		window_horizontal_pixels = WINDOW_HORIZONTAL_PIXELS_DEFAULT;
		window_vertical_pixels = WINDOW_VERTICAL_PIXELS_DEFAULT;
		window_horizontal_chars = WINDOW_HORIZONTAL_CHARS_DEFAULT;
		window_vertical_chars = WINDOW_VERTICAL_CHARS_DEFAULT;
		m_window_background_color = WINDOW_BACKGROUND_COLOR_DEFAULT;
		p_window = NULL;
	}
	
	DisplayManager& DisplayManager::getInstance() {
		static DisplayManager singleton;
		return singleton;
	}
	
	int DisplayManager::startUp() {
		//check to ensure we don't do it twice
		if (p_window != NULL) {
			return 0;
		}

		//create window
		p_window = new sf::RenderWindow(sf::VideoMode({ static_cast<unsigned int>(window_horizontal_pixels),
			static_cast<unsigned int>(window_vertical_pixels) }), WINDOW_TITLE_DEFAULT, sf::Style::Titlebar | sf::Style::Close);

		//disable mouse cursor
		p_window->setMouseCursorVisible(false);

		//synchronize refresh rate with monitor
		p_window->setVerticalSyncEnabled(true);

		//load font
		if (m_font.openFromFile(FONT_FILE_DEFAULT) == false) {
			std::cout << "Couldn't load font." << std::endl;
			return -1;
		}

		LM.writeLog("DisplayManager::startUp() - DM was started up");
		return Manager::startUp();
	}

	void DisplayManager::shutDown() {
		p_window->close();
		delete p_window;
		Manager::shutDown();
		LM.writeLog("DisplayManager::shutDown() - DM was shut down");
	}

	int DisplayManager::drawCh(Vector world_pos, char ch, Color color) const {
		//make sure the window is allocated
		if (p_window == NULL) {
			return -1;
		}

		//convert spaces (x,y) to pixels (x,y)
		Vector pixel_pos = spacesToPixels(world_pos);

		// Draw background rectangle since text is "see through" in SFML.
		static sf::RectangleShape rectangle;
		rectangle.setSize(sf::Vector2f(charWidth(), charHeight() - 1));
		rectangle.setFillColor(m_window_background_color);
		rectangle.setPosition({ pixel_pos.getX() + charWidth() / 10, pixel_pos.getY() + charHeight() / 5 });
		p_window->draw(rectangle);

		// Create character text to draw.
		static sf::Text text(m_font);
		text.setString(ch);
		text.setStyle(sf::Text::Bold); // Make bold, since looks better. 

		// Scale to right size.
		if (charWidth() < charHeight()) {
			text.setCharacterSize(charWidth() * 2);
		}
		else {
			text.setCharacterSize(charHeight() * 2);
		}

			// Set SFML color based on Dragonfly color.
		switch (color) {
		case YELLOW:
			text.setFillColor(sf::Color::Yellow);
			break;
		case RED:
			text.setFillColor(sf::Color::Red);
			break;
		case BLACK:
			text.setFillColor(sf::Color::Black);
			break;
		case GREEN:
			text.setFillColor(sf::Color::Green);
			break;
		case BLUE:
			text.setFillColor(sf::Color::Blue);
			break;
		case MAGENTA:
			text.setFillColor(sf::Color::Magenta);
			break;
		case CYAN:
			text.setFillColor(sf::Color::Cyan);
			break;
		case WHITE:
			text.setFillColor(sf::Color::White);
			break;
		}

		// Set position in window (in pixels).
		text.setPosition({ pixel_pos.getX(), pixel_pos.getY() });

		// Draw character.
		p_window->draw(text);
		return 0;
	}

	int DisplayManager::getHorizontal() const {
		return window_horizontal_chars;
	}

	int DisplayManager::getVertical() const {
		return window_vertical_chars;
	}

	int DisplayManager::getHorizontalPixels() const {
		return window_horizontal_pixels;
	}

	int DisplayManager::getVerticalPixels() const {
		return window_vertical_pixels;
	}

	int DisplayManager::swapBuffers() {
		//make sure the window is allocated
		if (p_window == NULL) {
			return -1;
		}

		// Display current window.
		p_window->display();

		// Clear window to get ready for next draw.
		p_window->clear(m_window_background_color);

		return 0; //Success.
	}

	sf::RenderWindow* DisplayManager::getWindow() const {
		return p_window;
	}

	int DisplayManager::drawString(Vector pos, std::string str, Justification just, Color color) const {
		//make sure the window is allocated
		if (p_window == NULL) {
			return -1;
		}
		
		//get starting position
		Vector starting_pos = pos;
		switch (just) {
		case CENTER_JUSTIFIED:
			if (str.size() % 2 == 0) starting_pos.setX(pos.getX() - str.size() / 2); //even size
			else starting_pos.setX(pos.getX() - (str.size() + 1) / 2); //odd size
			break;
		case RIGHT_JUSTIFIED:
			starting_pos.setX(pos.getX() - str.size());
			break;
		case LEFT_JUSTIFIED:
		default:
			break;
		}

		//Draw string character by character
		for (int i = 0; i < str.size(); i++) {
			Vector temp_pos(starting_pos.getX() + i, starting_pos.getY());
			drawCh(temp_pos, str[i], color);
		}

		//return success
		return 0;
	}

	bool DisplayManager::setBackgroundColor(df::Color new_color) {
		switch (new_color) {
		case YELLOW:
			m_window_background_color = sf::Color::Yellow;
			break;
		case RED:
			m_window_background_color = sf::Color::Red;
			break;
		case BLACK:
			m_window_background_color = sf::Color::Black;
			break;
		case GREEN:
			m_window_background_color = sf::Color::Green;
			break;
		case BLUE:
			m_window_background_color = sf::Color::Blue;
			break;
		case MAGENTA:
			m_window_background_color = sf::Color::Magenta;
			break;
		case CYAN:
			m_window_background_color = sf::Color::Cyan;
			break;
		case WHITE:
			m_window_background_color = sf::Color::White;
			break;
		default:
			return false; //undefined color
		}
		return true;
	}
	
	float charHeight() {
		return DM.getVerticalPixels() / DM.getVertical();
	}

	float charWidth() {
		return DM.getHorizontalPixels() / DM.getHorizontal();
	}

	Vector spacesToPixels(Vector spaces) {
		return Vector(spaces.getX() * charWidth(), spaces.getY() * charHeight());
	}

	Vector pixelsToSpaces(Vector pixels) {
		return Vector(pixels.getX() / charWidth(), pixels.getY() / charHeight());
	}

	
}//end of namespace df
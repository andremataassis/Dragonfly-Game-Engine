#pragma once
#include <SFML/Graphics.hpp>
#include "Color.h"
#include "Manager.h"
#include "Vector.h"

// Two-letter acronym for easier access to manager.
#define DM df::DisplayManager::getInstance()

namespace df {
	// Defaults for SFML window.
	const int WINDOW_HORIZONTAL_PIXELS_DEFAULT = 1024;
	const int WINDOW_VERTICAL_PIXELS_DEFAULT = 768;
	const int WINDOW_HORIZONTAL_CHARS_DEFAULT = 80;
	const int WINDOW_VERTICAL_CHARS_DEFAULT = 24;
	const int WINDOW_STYLE_DEFAULT = sf::Style::Titlebar;
	const sf::Color WINDOW_BACKGROUND_COLOR_DEFAULT = sf::Color::Black;
	const std::string WINDOW_TITLE_DEFAULT = "Dragonfly";
	const std::string FONT_FILE_DEFAULT = "df-font.ttf";

	/*The enumerated type enum Justification allows drawing the string
	to the left of the (x,y) position, centered on the (x,y) position or to the right of the (x,y)
	position*/
	enum Justification {
		LEFT_JUSTIFIED,
		CENTER_JUSTIFIED,
		RIGHT_JUSTIFIED,
	};

	class DisplayManager : public Manager {
	private:
		//singleton pattern
		DisplayManager();
		DisplayManager(DisplayManager const&);
		void operator=(DisplayManager const&);
		// ^^^^^^^^^^^^^^
		sf::Font m_font;                // Font used for ASCII graphics.
		sf::RenderWindow* p_window;   // Pointer to SFML window.
		int window_horizontal_pixels; // Horizontal pixels in window.
		int window_vertical_pixels;   // Vertical pixels in window.
		int window_horizontal_chars;  // Horizontal ASCII spaces in window.
		int window_vertical_chars;    // Vertical ASCII spaces in window.
		sf::Color m_window_background_color; //Background window color

	public:
		//Get the one and only instance of DisplayManager
		static DisplayManager& getInstance();

		// Open graphics window ready for text-based display.
		// Return 0 if ok, else -1.
		int startUp();

		// Close graphics window.
		void shutDown();

		// Draw a character at screen location (x,y) with color.
		// Return 0 if ok, else -1.
		int drawCh(Vector world_pos, char ch, Color color) const;

		//Draw string at window location (x,y) with default color
		//justified left, center or right
		//return 0 if ok, -1 if not
		int drawString(Vector pos, std::string str, Justification just, Color color) const;

		// Return window's horizontal maximum (in characters).
		int getHorizontal() const;

		// Return window's vertical maximum (in characters).
		int getVertical() const;

		// Return window's horizontal maximum (in pixels).
		int getHorizontalPixels() const;

		// Return window's vertical maximum (in pixels).
		int getVerticalPixels() const;

		// Render current display buffer.
		// Return 0 if ok, else -1.
		int swapBuffers();

		// Return pointer to SFML drawing window.
		sf::RenderWindow* getWindow() const;

		//set default background color. return true if ok, false otherwise
		bool setBackgroundColor(df::Color new_color);
	};

	// Compute character height, based on window size and font.
	float charHeight();

	// Compute character width, based on window size and font.
	float charWidth();

	// Convert ASCII spaces (x,y) to window pixels (x,y).
	Vector spacesToPixels(Vector spaces);

	// Convert window pixels (x,y) to ASCII spaces (x,y).
	Vector pixelsToSpaces(Vector pixels);
}//end of namespace df
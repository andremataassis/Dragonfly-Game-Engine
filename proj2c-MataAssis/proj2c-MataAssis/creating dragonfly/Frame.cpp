#include "Frame.h"
#include "DisplayManager.h"

namespace df {
	Frame::Frame() {
		m_frame_str = "";
		m_width = 0;
		m_height = 0;
	}

	Frame::Frame(int new_width, int new_height, std::string frame_str) {
		m_frame_str = frame_str;
		m_height = new_height;
		m_width = new_width;
	}

	void Frame::setWidth(int new_width) {
		m_width = new_width;
	}

	int Frame::getWidth() const {
		return m_width;
	}

	void Frame::setHeight(int new_height) {
		m_height = new_height;
	}

	int Frame::getHeight() const {
		return m_height;
	}

	void Frame::setString(std::string new_frame_str) {
		m_frame_str = new_frame_str;
	}

	std::string Frame::getString() const {
		return m_frame_str;
	}

	int Frame::draw(Vector position, Color color) const {
		if (m_frame_str.empty() == true) {
			return -1;
		}

		//Determine offset, since draw will be centered
		float x_offset = getWidth() / 2;
		float y_offset = getHeight() / 2;

		for (int y = 0; y < m_height; y++) {
			for (int x = 0; x < m_width; x++) {
				Vector temp_pos(position.getX() + x - x_offset,
					position.getY() + y - y_offset);
				DM.drawCh(temp_pos, m_frame_str[y*m_width + x], color);
			}
		}

		return 0;
	}

	bool Frame::operator==(const Frame& other) const {
		return getHeight() == other.getHeight() &&
			getWidth() == other.getWidth() &&
			getString() == other.getString();
	}
}
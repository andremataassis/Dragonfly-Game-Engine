#include "Animation.h"
#include "LogManager.h"

namespace df {
	Animation::Animation() {
		m_p_sprite = NULL;
		m_name = "";
		m_index = 0;
		m_slowdown_count = 0;
	}

	void Animation::setSprite(Sprite* p_new_sprite) {
		m_index = 0;
		m_slowdown_count = p_new_sprite->getSlowdown();
		m_p_sprite = p_new_sprite;
	}

	Sprite* Animation::getSprite() const {
		return m_p_sprite;
	}

	void Animation::setName(std::string new_name) {
		m_name = new_name;
	}

	std::string Animation::getName() const {
		return m_name;
	}

	void Animation::setIndex(int new_index) {
		m_index = new_index;
	}

	int Animation::getIndex() const {
		return m_index;
	}

	void Animation::setSlowdownCount(int new_slowdown_count) {
		m_slowdown_count = new_slowdown_count;
	}

	int Animation::getSlowdownCount() const {
		return m_slowdown_count;
	}

	int Animation::draw(Vector position) {
		if (m_p_sprite == NULL) {
			return -1; //sprite not loaded
		}

		//Ask sprite to draw current frame
		int index = getIndex();
		m_p_sprite->draw(index, position);

		if (getSlowdownCount() == -1) {
			return 0; //animation is frozen
		}

		//Increment counter
		int count = getSlowdownCount();
		count++;

		if (count >= m_p_sprite->getSlowdown()) {
			count = 0; //Reset counter
			index++; //advance frame

			//If at last frame, loop to beginning
			if (index >= m_p_sprite->getFrameCount()) {
				index = 0;
			}

			setIndex(index);
		}

		setSlowdownCount(count);
		return 0; //animated succesfully
	}

	Box Animation::getBox() const {
		if (m_p_sprite == NULL) {
			Box box(Vector(-0.5, -0.5), 0.99, 0.99);
			return box;
		}

		//Create box centered around sprite
		Vector corner(-1 * m_p_sprite->getWidth() / 2.0, -1 * m_p_sprite->getHeight() / 2.0);
		Box box(corner, m_p_sprite->getWidth(), m_p_sprite->getHeight());

		//Return box
		return box;
	}
}
#include "Music.h"

namespace df {
	Music::Music() {
		m_label = "";
	}

	int Music::loadMusic(std::string filename) {
		if (m_music.openFromFile(filename) == false) {
			return -1;
		}
		return 0;
	}

	void Music::setLabel(std::string new_label) {
		m_label = new_label;
	}

	std::string Music::getLabel() const {
		return m_label;
	}

	void Music::play(bool loop) {
		if (loop) {
			m_music.setLooping(true);
		}
		else m_music.setLooping(false);
		m_music.play();
	}

	void Music::stop() {
		m_music.stop();
	}

	void Music::pause() {
		m_music.pause();
	}

	sf::Music* Music::getMusic() {
		return &m_music;
	}
}
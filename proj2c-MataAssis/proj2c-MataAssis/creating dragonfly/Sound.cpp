#include "Sound.h"
#include "LogManager.h"

namespace df {
	df::Sound::Sound() {
		m_p_sound = NULL;
		m_label = "";
	}

	Sound::~Sound() {
		if (m_p_sound != NULL) {
			delete m_p_sound;
		}
	}

	int Sound::loadSound(std::string filename) {
		if (m_sound_buffer.loadFromFile(filename) == false) {
			return -1; //couldn't load!
		}

		m_p_sound = new sf::Sound(m_sound_buffer);
		return 0;
	}

	void Sound::setLabel(std::string new_label) {
		m_label = new_label;
	}

	std::string Sound::getLabel() const {
		return m_label;
	}

	void Sound::play(bool loop) {
		if (loop) {
			m_p_sound->setLooping(true);
		}
		else m_p_sound->setLooping(false);
		m_p_sound->play();
	}

	void Sound::stop() {
		m_p_sound->stop();
	}

	void Sound::pause() {
		m_p_sound->pause();
	}

	sf::Sound Sound::getSound() const {
		return *m_p_sound;
	}
}
#include "ResourceManager.h"
#include "LogManager.h"
#include <fstream>
#include <iostream>

namespace df {
	ResourceManager::ResourceManager() {
		setType("ResourceManager");
		sprite_count = 0;
		music_count = 0;
		sound_count = 0;
	}

	ResourceManager& ResourceManager::getInstance() {
		static ResourceManager singleton;
		return singleton;
	}

	int ResourceManager::startUp() {
		sprite_count = 0;
		LM.writeLog("ResourceManager::startUp() - RM was started");
		return Manager::startUp();
	}

	void ResourceManager::shutDown() {
		for (int i = 0; i < sprite_count; i++) {
			if (p_sprite[i] != NULL) {
				delete p_sprite[i];
			}
		}
		sprite_count = 0;
		music_count = 0;
		sound_count = 0;
		LM.writeLog("ResourceManager::shutDown() - RM was shut down");
		Manager::shutDown();
	}

	int ResourceManager::loadSprite(std::string filename, std::string label) {
		if (sprite_count == MAX_SPRITES) {
			LM.writeLog("ResourceManager::loadSprite - Reached max sprite count!");
			return -1; //full, so error
		}

		std::ifstream file;
		file.open(filename);
		if (file.is_open() == false) {
			LM.writeLog("ResourceManager::loadSprite - Failed to open file '%s'", filename.c_str());
			return -1; //failed to open file
		}


		//Read sprite Header
		std::string line = getLine(&file);
		int frames = atoi(line.c_str());
		line = getLine(&file);
		int width = atoi(line.c_str());
		line = getLine(&file);
		int height = atoi(line.c_str());
		line = getLine(&file);
		int slowdown = atoi(line.c_str());
		line = getLine(&file);
		Color color;
		if (line == "black") {
			color = BLACK;
		}
		else if (line == "white") {
			color = WHITE;
		}
		else if (line == "blue") {
			color = BLUE;
		}
		else if (line == "red") {
			color = RED;
		}
		else if (line == "yellow") {
			color = YELLOW;
		}
		else if (line == "magenta") {
			color = MAGENTA;
		}
		else if (line == "green") {
			color = GREEN;
		}
		else if (line == "cyan") {
			color = CYAN;
		}
		else {
			//Couldn't find color
			LM.writeLog("ResourceManager::loadSprite - Couldn't identify color '%s' in '%s'", line.c_str(),
				filename.c_str());
			return -1;
		}

		//make a new sprite
		Sprite* sprite = new Sprite(frames);
		sprite->setHeight(height);
		sprite->setWidth(width);
		sprite->setSlowdown(slowdown);
		sprite->setColor(color);

		//Read and add frames to Sprite
		for (int f = 1; f <= frames; f++) {
			std::string string = "";
			for (int h = 1; h <= height; h++) {
				string.append(getLine(&file));
			}
			Frame frame(width, height, string);
			sprite->addFrame(frame);
		}

		file.close();

		//if no errors in any of the above, add to resource manager with label
		sprite->setLabel(label);
		p_sprite[sprite_count] = sprite;
		sprite_count++;

		LM.writeLog("ResourceManager::loadSprite - Loaded Sprite in '%s' with label '%s' succesfully", filename.c_str(), label.c_str());
		return 0; //success!
	}

	int ResourceManager::unloadSprite(std::string label) {
		for (int i = 0; i < sprite_count; i++) {
			if (p_sprite[i]->getLabel() == label) {
				delete p_sprite[i];

				//Scoot everything over
				for (int j = i; j < sprite_count - 1; j++) {
					p_sprite[j] = p_sprite[j + 1];
				}

				sprite_count--;

				LM.writeLog("ResourceManager::unloadSprite - Unloaded Sprite with label '%s' succesfully", label.c_str());
				return 0;
			}
		}

		LM.writeLog("ResourceManager::unloadSprite - Couldn't find Sprite with label '%s' to unload", label.c_str());
		return -1; //Sprite not found
	}

	Sprite* ResourceManager::getSprite(std::string label) const {
		for (int i = 0; i < sprite_count; i++) {
			if (p_sprite[i]->getLabel() == label) {
				return p_sprite[i];
			}
		}

		return NULL; //Sprite not found
	}

	std::string getLine(std::ifstream* p_file) {
		std::string line = "";
		if (!std::getline(*p_file, line)) {
			//if failed, returned failure
			return "";
		}

		return line;
	}

	//Audio

	int ResourceManager::loadSound(std::string filename, std::string label) {
		if (sound_count == MAX_SOUNDS) {
			LM.writeLog("ResourceManager::loadSound - Sound array full!");
			return -1;
		}

		if (sound[sound_count].loadSound(filename) == -1) {
			LM.writeLog("ResourceManager::loadSound - Unable to load sound '%s' from file '%s'", label.c_str(), filename.c_str());
			return -1;
		}

		//All is well
		sound[sound_count].setLabel(label);
		sound_count++;
		LM.writeLog("ResourceManager::loadSound - Loaded sound with label '%s' in '%s' succesfully", label.c_str(), filename.c_str());
		return 0;
	}

	int ResourceManager::unloadSound(std::string label) {
		for (int i = 0; i < sound_count; i++) {
			if (label == sound[i].getLabel()) {
				for (int j = i; j < sound_count - 1; j++) {
					sound[j] = sound[j + 1];
				}
				sound[sound_count - 1] = Sound{};
				sound_count--;
				LM.writeLog("ResourceManager::unloadSound - Unloaded sound with label %s succesfully", label.c_str());
				return 0;
			}
		}

		LM.writeLog("ResourceManager::unloadSound - Unable to unload sound %s", label.c_str());
		return -1;
	}

	Sound* ResourceManager::getSound(std::string label) {
		for (int i = 0; i < sound_count; i++) {
			if (label == sound[i].getLabel()) {
				return &sound[i];
			}
		}

		return NULL;
	}

	int ResourceManager::loadMusic(std::string filename, std::string label) {
		if (music_count == MAX_MUSICS) {
			LM.writeLog("ResourceManager::loadMusic - Music array full!");
			return -1;
		}

		if (music[music_count].loadMusic(filename) == -1) {
			LM.writeLog("ResourceManager::loadMusic - Unable to load music '%s' from file '%s'", label.c_str(), filename.c_str());
			return -1;
		}

		//All is well
		music[music_count].setLabel(label);
		music_count++;
		LM.writeLog("ResourceManager::loadMusic - Loaded music with label '%s' from file '%s' succesfully", label.c_str(), filename.c_str());
		return 0;
	}

	int ResourceManager::unloadMusic(std::string label) {
		for (int i = 0; i < music_count; i++) {
			if (label == music[i].getLabel()) {
				music[i].setLabel("");
				LM.writeLog("ResourceManager::unloadMusic - Unloaded music with label %s succesfully", label.c_str());
				return 0;
			}
		}

		LM.writeLog("ResourceManager::unloadMusic - Unable to unload music %s", label.c_str());
		return -1;
	}

	Music* ResourceManager::getMusic(std::string label) {
		for (int i = 0; i < music_count; i++) {
			if (label == music[i].getLabel()) {
				return &music[i];
			}
		}

		return NULL;
	}

	//Helper methods

	std::vector<std::string> readData(std::ifstream* p_file, std::string delimiter) {
		std::vector<std::string> data;
		
		std::string beginning = "<" + delimiter + ">";
		std::string ending = "</" + delimiter + ">";

		//Check for beginning
		std::string s = getLine(p_file);
		while (s != ending && !s.empty()) {
			data.push_back(s);
			s = getLine(p_file);
		}

		//if ending not found, then error
		if (s.empty()) {
			return std::vector<std::string>(); //error
		}

		return data;
	}

	int matchLineInt(std::vector<std::string>* p_data, const char* token) {
		int number = -1;
		
		//Loop through all lines
		auto i = p_data->begin(); //vector iterator
		while (i != p_data->end()) {
			std::string line = *i;
			if (i->compare(0, strlen(token), token) == 0) {
				number = atoi(line.substr(strlen(token) + 1).c_str());
				i = p_data->erase(i);
			}
			else {
				i++;
			}
		}
		return number;
	}

	std::string matchLineStr(std::vector<std::string>* p_data, const char* token) {
		std::string string = "";

		//Loop through all lines
		auto i = p_data->begin(); //vector iterator
		while (i != p_data->end()) {
			std::string line = *i;
			if (i->compare(0, strlen(token), token) == 0) {
				string = line.substr(strlen(token) + 1);
				i = p_data->erase(i);
			}
			else {
				i++;
			}
		}
		return string;
	}

	Frame matchFrame(std::vector<std::string>* p_data, int width, int height) {
		std::string line, frame_str;

		for (int h = 1; h < height; h++) {
			line = p_data->front();

			if (line.length() != width) {
				return Frame(); //error
			}

			p_data->erase(p_data->begin());

			frame_str += line;
		}

		line = p_data->front();
		if (line != END_FRAME_TOKEN) {
			return Frame(); //error
		}
		p_data->erase(p_data->begin());

		Frame frame(width, height, frame_str);
		return frame;
	}
}
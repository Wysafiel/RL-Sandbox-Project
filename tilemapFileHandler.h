#pragma once
#include <string>
#include <fstream>
#include "tilemap.h"

template<unsigned int width, unsigned int height>
class tilemapFileHandler {
private:
	tilemap<width, height>& map;
	std::string fileDirectory = "maps/";
	std::string fileFormat = ".txt";

public:
	tilemapFileHandler(tilemap<width, height>& map) : map(map) {}

	void save(std::string filename) {
		filename += std::to_string(width) + std::to_string(height);
		std::ofstream file(fileDirectory + filename + fileFormat);
		file << "TILEMAP\n" << width << '\n' << height << '\n';
		file << "GRAVITY\n" << map.getGravityState() <<'\n';
		file << "MOVEMENTS\n";
		file << map.getUpMovement() << '\n';
		file << map.getDownMovement() << '\n';
		file << map.getRightMovement() << '\n';
		file << map.getLeftMovement() << '\n';
		file << "START\n";
		for (int i = 0; i < width * height; ++i) {
			if (map.isStartingTile(&map.getTile(i))) {
				file << i << '\n';
				break;
			}
		}
		file << "REWARDS\n";
		for (int i = 0; i < width * height; ++i) {
			if (map.isReward(&map.getTile(i))) {
				file << i << '\n' << map.getReward(&map.getTile(i)) <<'\n';
			}
		}
		file << "ENDREWARDS\n";
		file << "TILES\n";
		for (int i = 0; i < width * height; ++i) {
			file << static_cast<int>(map.getTile(i).getType()) << '\n';
		}
		file << "ENDTILES\n";
		file.close();
	}

	bool load(std::string filename) {
		filename += std::to_string(width) + std::to_string(height);
		std::ifstream file(fileDirectory + filename + fileFormat);
		if (!file.is_open()) return false;
		try {
			std::string str;
			int start;
			bool gravity;
			bool sizeSettled{ false };
			bool gravitySettled{ false };
			bool movementsSettled{ false };
			bool startSettled{ false };
			bool tilesSettled{ false };
			std::array<int, 4> movements;
			std::vector<std::pair<int, float>> rewards;
			std::vector<int> tiles;
			while (std::getline(file, str)) {
				if (str == "TILEMAP") {
					for (int i = 0; i < 2; ++i) {
						if (!std::getline(file, str)) return false;
						int n = std::stoi(str);
						int m = (i % 2 == 0) ? width : height;
						if (n != m) return false;
					}
					sizeSettled = true;
				}
				else if (str == "GRAVITY") {
					if (!std::getline(file, str)) return false;
					gravity = static_cast<bool>(std::stoi(str));
					gravitySettled = true;
				}
				else if (str == "MOVEMENTS") {
					for (int i = 0; i < 4; ++i) {
						if (!std::getline(file, str)) return false;
						movements[i] = std::stoi(str);
					}
					movementsSettled = true;
				}
				else if (str == "START") {
					if (!std::getline(file, str)) return false;
					start = std::stoi(str);
					startSettled = true;
				}
				else if (str == "REWARDS") {
					bool valid = false;
					while (std::getline(file, str)) {
						if (str == "ENDREWARDS") {
							valid = true;
							break;
						}
						int t = std::stoi(str);
						if (!std::getline(file, str)) return false;
						rewards.push_back({ t, std::stof(str) });
					}
					if (!valid) return false;
				}
				else if (str == "TILES") {
					bool valid = false;
					while (std::getline(file, str)) {
						if (str == "ENDTILES") {
							valid = true;
							break;
						}
						tiles.push_back(std::stoi(str));
					}
					if (!valid) return false;
					tilesSettled = true;
				}
			}
			if (!sizeSettled || !gravitySettled || !movementsSettled || !startSettled || !tilesSettled) return false;
			if (tiles.size() != width * height) return false;
			if (start < 0 || start >= width * height) return false;
			for (int i = 0; i < width * height; ++i) {
				map.getTile(i).setType(static_cast<terrain>(tiles[i]));
			}
			for (int i = 0; i < rewards.size(); ++i) {
				auto [t, r] = rewards[i];
				map.setReward(&map.getTile(t), r);
			}
			map.setStartingTile(&map.getTile(start));
			map.setGravityState(gravity);
			map.setUpMovement(movements[0]);
			map.setDownMovement(movements[1]);
			map.setRightMovement(movements[2]);
			map.setLeftMovement(movements[3]);
			return true;
		}
		catch(const std::exception&) {
			return false;
		}
	}
};
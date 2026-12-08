#pragma once
#include <SFML/Graphics.hpp>
#include <atomic>

struct fonts {
private:
	inline static std::atomic<bool> initialized = false;
public:
	inline static sf::Font superJoyful;

	static bool initialize() {
		if (initialized.load()) return true;
		initialized.store(
			(superJoyful.openFromFile("fonts/superJoyful.ttf"))
		);
		return initialized.load();
	}
};

struct colors {
public:
	inline static sf::Color grass{ 104, 150, 74 };
	inline static sf::Color stone{ 82, 82, 79 };
	inline static sf::Color water{ 58, 130, 168 };
	inline static sf::Color air{ 168, 200, 220 };
	inline static sf::Color player{ 188, 50, 62 };
	inline static sf::Color reward{ 240, 198, 88 };
	inline static sf::Color menu{ 62, 68, 80 };
	inline static sf::Color plusButton{ 178, 82, 79 };
	inline static sf::Color minusButton{ 84, 158, 168 };
	inline static sf::Color startButton{ 92, 138, 92 };
};
#pragma once
#include <SFML/Graphics.hpp>
#include "tilemap.h"
#include "resources.h"


template <unsigned int width, unsigned int height>
class tilemapRenderer {
private:
	const tilemap<width, height>& map;
	sf::RectangleShape square;
	sf::CircleShape circle;
	float sizeX;
	float sizeY;

	void changeColor(const tile* t) {
		if (map.isReward(t)) square.setOutlineColor(colors::reward);
		else if (map.isStartingTile(t)) {
			square.setOutlineColor(colors::player);
		}
		else square.setOutlineColor(sf::Color::Transparent);
		switch (t->getType()) {
		case terrain::grass:
			square.setFillColor(colors::grass);
			break;
		case terrain::water:
			square.setFillColor(colors::water);
			break;
		case terrain::air:
			square.setFillColor(colors::air);
			break;
		case terrain::stone:
			square.setFillColor(colors::stone);
			break;
		}
	}
public:
	tilemapRenderer(const tilemap<width, height>& map, sf::Vector2u windowSize) : map(map) {
		auto [windowX, windowY] = windowSize;
		sizeX = static_cast<float>(windowX) / width;
		sizeY = static_cast<float>(windowY) / height;
		float radius = (sizeX + sizeY) * 0.25f;
		square.setSize({ sizeX, sizeY });
		square.setOutlineThickness(-radius / 3.f);
		circle.setOutlineThickness(radius / 10.f);
		circle.setRadius(radius);
		circle.setOrigin({ radius, radius });
		circle.setPointCount(60);
		circle.setFillColor(colors::player);
		circle.setOutlineColor(sf::Color::Black);
	}

	void drawEnviroment(sf::RenderTarget& window) {
		for (int i = 0; i < height; ++i) {
			for (int j = 0; j < width; ++j) {
				square.setPosition({ sizeX * j, sizeY * (height - i - 1)});
				const auto& t = map.getTile(map.getIndex(j, i));
				changeColor(&t);
				window.draw(square);
			}
		}
	}

	void drawAgent(sf::RenderTarget& window, int state) {
		auto [x, y] = map.getCoordinates(state);
		float posX = sizeX * x + sizeX * 0.5f;
		float posY = sizeY * (height-y) - sizeY * 0.5f;
		circle.setPosition({ posX, posY });
		window.draw(circle);
	}
};
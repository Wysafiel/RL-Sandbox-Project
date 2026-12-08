#pragma once
#include "resources.h"
#include <sfml/Graphics.hpp>

class button {
private:
	sf::RectangleShape box;
	sf::Text text;

	void centerText() {
		sf::FloatRect rect = text.getLocalBounds();
		text.setOrigin({ rect.position.x + rect.size.x / 2.f, 
			rect.position.y + rect.size.y / 2.f });
	}

	void resizeText() {
		float sizeX = box.getSize().x;
		float sizeY = box.getSize().y;
		int size = std::min(sizeX, sizeY)*0.8;
		text.setCharacterSize(size);
	}

	void alignText() {
		float sizeX = box.getSize().x;
		float sizeY = box.getSize().y;
		float posX = box.getPosition().x;
		float posY = box.getPosition().y;
		text.setPosition({ posX + sizeX / 2.f, posY + sizeY / 2.f });
	}
public:
	button() : text(fonts::superJoyful) {}

	void setPosition(sf::Vector2f pos) {
		box.setPosition(pos);
		alignText();
	}

	void setSize(sf::Vector2f size) {
		box.setSize(size);
		resizeText();
	}

	void setString(std::string str) {
		text.setString(str);
		centerText();
	}

	void setColor(sf::Color boxColor, sf::Color textColor=sf::Color::Black) {
		box.setFillColor(boxColor);
		text.setFillColor(textColor);
	}

	void setOutlineThickness(float outlineThickness, float textThickness=0) {
		box.setOutlineThickness(outlineThickness);
		text.setOutlineThickness(textThickness);
	}

	void setOutlineColor(sf::Color outlineColor) {
		box.setOutlineColor(outlineColor);
	}

	void setTextOutlineColor(sf::Color outlineColor) {
		text.setOutlineColor(outlineColor);
	}

	bool isClicked(sf::Vector2f click) {
		return box.getGlobalBounds().contains(click);
	}

	void draw(sf::RenderTarget& window) {
		window.draw(box);
		window.draw(text);
	}
};
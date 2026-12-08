#pragma once
#include <SFML/Graphics.hpp>
#include "resources.h"

template <unsigned int width, unsigned int height>
class editor {
protected:
	std::vector<std::string> commands;
	float sizeX;
	float sizeY;
	float textSize;
	bool commandsVisible;

	sf::Text text;

	void drawCommands(sf::RenderTarget& window) {
		if (!commandsVisible) return;
		for (int i = 0; i < commands.size(); ++i) {
			text.setPosition({ textSize, textSize + textSize * i });
			text.setString(commands[i]);
			window.draw(text);
		}
	}
public:
	editor(sf::Vector2u windowSize) : text(fonts::superJoyful), commandsVisible(true) {
		sizeX = static_cast<float>(windowSize.x)/width;
		sizeY = static_cast<float>(windowSize.y)/height;
		textSize = std::min(0.03f*windowSize.x, 0.03f*windowSize.y);
		text.setCharacterSize(static_cast<unsigned int>(textSize));
		text.setOutlineThickness(textSize / 10.f);
		text.setOutlineColor(sf::Color::Black);
	}
	virtual ~editor() = default;
	virtual void handleEvents(sf::RenderWindow& window, const sf::Event& event) {};
	virtual void update(sf::RenderWindow& window) {};
	virtual void draw(sf::RenderTarget& window) {};

	void setCommandsVisibility(bool visibility) {
		commandsVisible = visibility;
	}
	bool getCommandsVisibility() const {
		return commandsVisible;
	}
};
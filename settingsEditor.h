#pragma once
#include "editor.h"
#include "tilemapRenderer.h"
#include "button.h"

template <unsigned int width, unsigned int height>
class settingsEditor : public editor<width, height> {
private:
	tilemap<width, height>& map;
	float portionX;
	float portionY;
	int maxValue{ 10 };
	std::array<std::string, 5> textStrings{
		"Gravity : ", "Up :      ", "Down :    ", "Right :   ", "Left :    "
	};
	std::array<int, 5> textValues;
	std::array<button, 5> plusButtons;
	std::array<button, 5> minusButtons;

	sf::Text text;
	sf::Text textButton;
	sf::RectangleShape box;
	sf::RectangleShape background;

	void drawText(sf::RenderTarget& window) {
		for (int i = 0; i < 5; ++i) {
			text.setPosition({ portionX, portionY * 2.f +portionY * i * 2 });
			text.setString(textStrings[i]);
			window.draw(text);
			text.setPosition({ portionX * 5, portionY*2.f + portionY * i * 2 });
			text.setString(std::to_string(textValues[i]));
			window.draw(text);
		}
	}

	void drawButtons(sf::RenderTarget& window) {
		for (int i = 0; i < 5; ++i) {
			plusButtons[i].draw(window);
			minusButtons[i].draw(window);
		}
	}

	void increaseValues(int index, int value) {
		int newValue = textValues[index] + value;
		if (newValue < 0 || newValue > maxValue) return;
		else if (index == 0 && newValue > 1) return;
		switch (index) {
		case 0:
			map.setGravityState(newValue);
			break;
		case 1:
			map.setUpMovement(newValue);
			break;
		case 2:
			map.setDownMovement(newValue);
			break;
		case 3:
			map.setRightMovement(newValue);
			break;
		case 4:
			map.setLeftMovement(newValue);
			break;
		default:
			break;
		}
	}

public:
	settingsEditor(sf::Vector2u windowSize, tilemap<width, height>& map)
	: editor<width, height>(windowSize), map(map), text(fonts::superJoyful), textButton(fonts::superJoyful)
	{
		this->commands = { "esc = hide commands", "tab = leave settings" };
		portionX = windowSize.x / 12.f;
		portionY = windowSize.y / 12.f;
		background.setSize({ windowSize.x * 1.f, windowSize.y * 1.f });
		background.setPosition({ 0.f, 0.f });
		background.setFillColor(colors::menu);
		text.setCharacterSize(portionY);
		text.setFillColor(sf::Color::White);
		text.setOutlineColor(sf::Color::Black);
		text.setOutlineThickness(portionY / 10.f);
		updateText();
	}

	void initializeButtons() {
		for (int i = 0; i < 5; ++i) {
			plusButtons[i].setSize({ portionX, portionY });
			plusButtons[i].setPosition({ portionX * 7, portionY * 2.f + portionY * i * 2 });
			plusButtons[i].setColor(colors::plusButton, sf::Color::White);
			plusButtons[i].setString("+");
			plusButtons[i].setOutlineColor(sf::Color::Black);
			plusButtons[i].setTextOutlineColor(sf::Color::Black);
			plusButtons[i].setOutlineThickness(std::min(portionX, portionY) / 10.f, std::min(portionX, portionY) / 10.f);
			minusButtons[i].setSize({ portionX, portionY });
			minusButtons[i].setPosition({ portionX * 9, portionY * 2.f + portionY * i * 2 });
			minusButtons[i].setColor(colors::minusButton, sf::Color::White);
			minusButtons[i].setString("-");
			minusButtons[i].setOutlineColor(sf::Color::Black);
			minusButtons[i].setTextOutlineColor(sf::Color::Black);
			minusButtons[i].setOutlineThickness(std::min(portionX, portionY)/10.f, std::min(portionX, portionY)/10.f);
		}
		plusButtons[0].setString("T");
		minusButtons[0].setString("F");
	}

	void updateText() {
		textValues[0] = map.getGravityState();
		textValues[1] = map.getUpMovement();
		textValues[2] = map.getDownMovement();
		textValues[3] = map.getRightMovement();
		textValues[4] = map.getLeftMovement();
	}

	void handleEvents(sf::RenderWindow& window, const sf::Event& event) override {
		if (const auto* button = event.getIf<sf::Event::MouseButtonPressed>()) {
			if (button->button == sf::Mouse::Button::Left) {
				auto click = window.mapPixelToCoords(sf::Mouse::getPosition(window));
				for (int i = 0; i < 5; ++i) {
					if (plusButtons[i].isClicked(click)) {
						increaseValues(i, 1);
						updateText();
						break;
					} 
					else if (minusButtons[i].isClicked(click)) {
						increaseValues(i, -1);
						updateText();
						break;
					}
				}
			}
		}
	}

	void update(sf::RenderWindow& window) override {
		auto click = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		for (int i = 0; i < 5; ++i) {
			if (plusButtons[i].isClicked(click)) {
				plusButtons[i].setOutlineColor(sf::Color::White);
			}
			else plusButtons[i].setOutlineColor(sf::Color::Black);
			if (minusButtons[i].isClicked(click)) {
				minusButtons[i].setOutlineColor(sf::Color::White);
			}
			else minusButtons[i].setOutlineColor(sf::Color::Black);
		}
	}

	void draw(sf::RenderTarget& window) override {
		window.draw(background);
		drawText(window);
		drawButtons(window);
		this->drawCommands(window);
	}
};
#pragma once
#include "gameManager.h"

class gameMenu {
private:
	std::atomic_flag runned = ATOMIC_FLAG_INIT;

	sf::RenderWindow window;
	sf::View view;
	sf::Text text;
	button startButton;
	button menu;

	std::array<button, 2> sizeButtons;
	std::array<button, 2> presetButtons;
	int sizeIndex{ 2 };
	int presetIndex{ 0 };

	const unsigned int windowX;
	const unsigned int windowY;
	const float sizeX;
	const float sizeY;

	static constexpr std::array<unsigned int, 6> widths{ 16, 32, 48, 64, 80, 96 };
	static constexpr std::array<unsigned int, 6> heights{ 10, 20, 30, 40, 50, 60 };
	static constexpr std::array<tilemapPreset, 2> presets{ tilemapPreset::topdown, tilemapPreset::platform };

	void start() {
		baseManager* manager = nullptr;
		switch (sizeIndex){
		case 0:
			manager = new gameManager<widths[0], heights[0]>(windowX, windowY, presets[presetIndex]);
			break;
		case 1:
			manager = new gameManager<widths[1], heights[1]>(windowX, windowY, presets[presetIndex]);
			break;
		case 2:
			manager = new gameManager<widths[2], heights[2]>(windowX, windowY, presets[presetIndex]);
			break;
		case 3:
			manager = new gameManager<widths[3], heights[3]>(windowX, windowY, presets[presetIndex]);
			break;
		case 4:
			manager = new gameManager<widths[4], heights[4]>(windowX, windowY, presets[presetIndex]);
			break;
		case 5:
			manager = new gameManager<widths[5], heights[5]>(windowX, windowY, presets[presetIndex]);
			break;
		default:
			return;
		}
		window.close();
		manager->run();
		delete manager;
		window.create(sf::VideoMode({ windowX, windowY }), "RL-SANDBOX");
	}

	void update() {
		auto click = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		for (int i = 0; i < 2; ++i) {
			if (sizeButtons[i].isClicked(click)) sizeButtons[i].setOutlineColor(sf::Color::White);
			else sizeButtons[i].setOutlineColor(sf::Color::Black);
			if (presetButtons[i].isClicked(click)) presetButtons[i].setOutlineColor(sf::Color::White);
			else presetButtons[i].setOutlineColor(sf::Color::Black);
		}
		if (startButton.isClicked(click)) startButton.setOutlineColor(sf::Color::White);
		else startButton.setOutlineColor(sf::Color::Black);
	}

	void drawText() {
		text.setPosition({ sizeX, sizeY * 3.f });
		text.setString("Size: "+std::to_string(widths[sizeIndex])+'x'+std::to_string(heights[sizeIndex]));
		window.draw(text);
		text.setPosition({ sizeX, sizeY * 5.f });
		text.setString(presetIndex % 2 == 0 ? "Topdown" : "Platform");
		window.draw(text);
	}

	void initializeButtons() {
		for (int i = 0; i < 2; ++i) {
			sizeButtons[i].setSize({ sizeX, sizeY });
			sizeButtons[i].setPosition({ sizeX*(6+2*i), sizeY * 3.f});
			sizeButtons[i].setColor(i % 2 == 0 ? colors::plusButton : colors::minusButton, sf::Color::White);
			sizeButtons[i].setString(i % 2 == 0 ? "+" : "-");
			sizeButtons[i].setOutlineThickness(sizeY / 10.f, sizeY/10.f);
			presetButtons[i].setSize({ sizeX, sizeY });
			presetButtons[i].setPosition({ sizeX * (6 + 2 * i), sizeY * 5.f });
			presetButtons[i].setColor(i % 2 == 0 ? colors::plusButton : colors::minusButton, sf::Color::White);
			presetButtons[i].setString(i % 2 == 0 ? "T" : "P");
			presetButtons[i].setOutlineThickness(sizeY / 10.f, sizeY/10.f);
		}
		startButton.setSize({ sizeX * 4.f, sizeY });
		startButton.setPosition({ sizeX * 3.f, sizeY * 8.f });
		startButton.setColor(colors::startButton, sf::Color::White);
		startButton.setOutlineThickness(sizeY / 10.f, sizeY/10.f);
		startButton.setOutlineColor(sf::Color::Black);
		startButton.setTextOutlineColor(sf::Color::Black);
		startButton.setString("START");
		menu.setSize({ sizeX * 4.f, sizeY });
		menu.setPosition({ sizeX * 3.f, sizeY * 1.f });
		menu.setColor(colors::menu, sf::Color::White);
		menu.setOutlineColor(sf::Color::Transparent);
		menu.setTextOutlineColor(sf::Color::Black);
		menu.setOutlineThickness(sizeY / 10.f, sizeY / 10.f);
		menu.setString("MENU");
	}

public:
	gameMenu(unsigned int windowX, unsigned int windowY) : 
		windowX(windowX), windowY(windowY), sizeX(windowX/10.f), sizeY(windowY/10.f),
		window(sf::VideoMode({ windowX, windowY }), "RL-SANDBOX"), text(fonts::superJoyful),
		view({windowX/2.f, windowY/2.f}, {windowX*1.f, windowY*1.f})
	{
		text.setCharacterSize(sizeY);
		text.setFillColor(sf::Color::White);
		text.setOutlineThickness(sizeY / 10.f);
		text.setOutlineColor(sf::Color::Black);

	}

	bool run() {
		if (runned.test_and_set()) return false;
		else if (!fonts::initialize()) {
			runned.clear();
			return false;
		}
		initializeButtons();
		while (window.isOpen()) {
			while (const std::optional event = window.pollEvent()) {
				if (event->is<sf::Event::Closed>()) {
					window.close();
				}
				else if (event->is<sf::Event::Resized>()) {
					window.setView(view);
				}
				else if (event->is<sf::Event::MouseButtonPressed>()) {
					auto click = window.mapPixelToCoords(sf::Mouse::getPosition(window));
					if (startButton.isClicked(click)) start();
					else for (int i = 0; i < 2; ++i) {
						int j = (i % 2 == 0) ? 1 : -1;
						if (sizeButtons[i].isClicked(click)) {
							if (sizeIndex + j < widths.size() && sizeIndex + j >= 0) {
								sizeIndex += j;
							}
						}
						else if (presetButtons[i].isClicked(click)) {
							presetIndex = i;
						}
					}
				}
			}
			update();
			window.clear(colors::menu);
			for (int i = 0; i < 2; ++i) {
				sizeButtons[i].draw(window);
				presetButtons[i].draw(window);
			}
			menu.draw(window);
			startButton.draw(window);
			drawText();
			window.display();
		}
		return true;
	}
};
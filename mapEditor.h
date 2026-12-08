#pragma once
#include "editor.h"
#include "tilemapRenderer.h"
#include "resources.h"

template <unsigned int width, unsigned int height>
class mapEditor : public editor<width, height> {
private:
	//enum
	enum class selectedMaterial {
		none,
		grass,
		stone,
		air,
		water,
		reward,
		bad,
		start
	};

	//data
	bool mousePressed{ false };
	selectedMaterial selected;
	tilemap<width, height>& map;
	tilemapRenderer<width, height> renderer;

	float rewardValue;

	//sfml
	sf::RectangleShape square;

	//functions
	tile* getTile(sf::Vector2f pos) {
		int x = pos.x / this->sizeX;
		int y = pos.y / this->sizeY;
		return map.at(map.getIndex(x, height - y - 1));
	}

	void setTile(tile* t) {
		switch (selected) {
		case selectedMaterial::grass:
			t->setType(terrain::grass);
			break;
		case selectedMaterial::stone:
			t->setType(terrain::stone);
			break;
		case selectedMaterial::air:
			t->setType(terrain::air);
			break;
		case selectedMaterial::water:
			t->setType(terrain::water);
			break;
		case selectedMaterial::reward:
			map.setReward(t, rewardValue);
			break;
		case selectedMaterial::start:
			map.setStartingTile(t);
			break;
		default:
			map.removeReward(t);
			break;
		}

	}
	void changeColor() {
		square.setOutlineColor(sf::Color::White);
		switch (selected) {
		case selectedMaterial::grass:
			square.setFillColor(colors::grass);
			break;
		case selectedMaterial::stone:
			square.setFillColor(colors::stone);
			break;
		case selectedMaterial::air:
			square.setFillColor(colors::air);
			break;
		case selectedMaterial::water:
			square.setFillColor(colors::water);
			break;
		case selectedMaterial::reward:
			square.setFillColor(colors::reward);
			break;
		case selectedMaterial::start:
			square.setFillColor(colors::player);
			break;
		default:
			square.setFillColor(sf::Color::Transparent);
			square.setOutlineColor(sf::Color::Transparent);
			break;
		}
	}

public:
	mapEditor(sf::Vector2u windowSize, tilemap<width, height>& map, float rewardValue) 
		: editor<width, height>(windowSize), map(map), renderer(map, windowSize), rewardValue(rewardValue)
	{
		selected = selectedMaterial::none;
		square.setSize({ this->sizeX, this->sizeY });
		square.setOutlineThickness(std::min(this->sizeX, this->sizeY) / 10.f);
		changeColor();
		this->commands = {"esc = hide commands", "tab = start training", "shift = file mode",
			"ctrl = map settings", "1 = grass", "2 = stone", "3 = air", 
			"4 = water", "5 = reward mark", "6 = start mark", "left click = unmark" };
	};


	void handleEvents(sf::RenderWindow& window, const sf::Event& event) override
	{
		if (const auto* button = event.getIf<sf::Event::MouseButtonPressed>()) {
			if (button->button == sf::Mouse::Button::Left) {
				mousePressed = true;
			}
			else if (button->button == sf::Mouse::Button::Right) {
				selected = selectedMaterial::none;
				changeColor();
			}
		}
		else if (const auto* button = event.getIf<sf::Event::MouseButtonReleased>()) {
			if (button->button == sf::Mouse::Button::Left) {
				mousePressed = false;
			}
		}
		else if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
			bool changed = true;
			switch (key->code) {
			case sf::Keyboard::Key::Num1: 
				selected = selectedMaterial::grass;
				break;
			case sf::Keyboard::Key::Num2:
				selected = selectedMaterial::stone;
				break;
			case sf::Keyboard::Key::Num3:
				selected = selectedMaterial::air;
				break;
			case sf::Keyboard::Key::Num4:
				selected = selectedMaterial::water;
				break;
			case sf::Keyboard::Key::Num5:
				selected = selectedMaterial::reward;
				break;
			case sf::Keyboard::Key::Num6:
				selected = selectedMaterial::start;
				break;
			default:
				changed = false;
				break;
			}
			if (changed) changeColor();
		}
	};

	void update(sf::RenderWindow& window) override
	{
		auto mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		square.setPosition(sf::Vector2f(mousePos));
		if (mousePressed) {
			auto* t = getTile(mousePos);
			if (t) setTile(t);
		}
	};

	void draw(sf::RenderTarget& window) override
	{
		renderer.drawEnviroment(window);
		this->drawCommands(window);
		window.draw(square);
	};
};
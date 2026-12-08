#pragma once
#include "editor.h"
#include "button.h"
#include "tilemapFileHandler.h"
#include "tilemapRenderer.h"

template <unsigned int width, unsigned int height>
class fileEditor : public editor<width, height> {
private:
	enum class messageState {
		none,
		saved,
		emptyString,
		loadingFailed,
		loaded
	};

	float sizeX;
	float sizeY;
	float posX;
	float posY;

	tilemapFileHandler<width, height> fileHandler;
	std::string str;
	constexpr static int maxCharacters{ 20 };

	sf::Text text;
	sf::Text message;
	sf::RectangleShape box;
	sf::RectangleShape background;

	button saveButton;
	button loadButton;

	void updateText() {
		text.setString(str);
		sf::FloatRect rect = text.getLocalBounds();
		text.setOrigin({ rect.position.x + rect.size.x / 2.f, this->textSize });
	}

	void updateMessage(messageState state) {
		switch (state) {
		case messageState::saved:
			message.setFillColor(sf::Color::Green);
			message.setString("Map Saved Successfully");
			break;
		case messageState::emptyString:
			message.setFillColor(sf::Color::Red);
			message.setString("Cannot Save/Load An Empty String");
			break;
		case messageState::loadingFailed:
			message.setFillColor(sf::Color::Red);
			message.setString("Loading Failed");
			break;
		case messageState::loaded:
			message.setFillColor(sf::Color::Green);
			message.setString("Map Loaded Successfully");
			break;
		default:
			message.setString("");
			break;
		}
		sf::FloatRect rect = message.getLocalBounds();
		message.setOrigin({ rect.position.x + rect.size.x / 2.f, this->textSize });
	}

	bool updateString(char c) {
		if (c == '-') {
			if (str.empty()) return false;
			str.pop_back();
		}
		else {
			if (str.size() >= maxCharacters) return false;
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)||
				sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift)) c = std::toupper(c);
			str += c;
		}
		updateText();
		updateMessage(messageState::none);
		return true;
	}

	void save() {
		if (str.empty()) updateMessage(messageState::emptyString);
		else {
			fileHandler.save(str);
			updateMessage(messageState::saved);
		}
	}

	void load() {
		if (str.empty()) updateMessage(messageState::emptyString);
		else {
			if (fileHandler.load(str)) updateMessage(messageState::loaded);
			else updateMessage(messageState::loadingFailed);
		}
	}

public:
	fileEditor(sf::Vector2u windowSize, tilemap<width, height>& map) :
		editor<width, height>(windowSize), fileHandler(map), text(fonts::superJoyful), message(fonts::superJoyful) {
		this->commands = { "esc = hide commands", "tab = leave files"};
		sizeX = this->textSize * 20.f;
		sizeY = this->textSize * 3;
		posX = (windowSize.x - sizeX) / 2.f;
		posY = (windowSize.y - sizeY) / 2.f;
		background.setSize({ windowSize.x * 1.f, windowSize.y * 1.f });
		background.setPosition({ 0.f, 0.f });
		background.setFillColor(colors::menu);
		box.setPosition({ posX, posY-(sizeY/2.f) });
		box.setSize({sizeX, sizeY});
		box.setOutlineThickness(-10.f);
		box.setOutlineColor(sf::Color::White);
		box.setFillColor(sf::Color::Black);
		text.setPosition({ posX +sizeX/2.f, posY});
		text.setCharacterSize(this->textSize*1.5f);
		text.setFillColor(sf::Color::White);
		message.setPosition({ posX+sizeX/2.f,posY+sizeY});
		message.setCharacterSize(this->textSize * 2.f);
		message.setOutlineThickness(this->textSize * 1.5f / 10.f);
		message.setOutlineColor(sf::Color::Black);
	}

	void initializeButtons() {
		saveButton.setSize({ sizeX / 2.5f, sizeY });
		saveButton.setPosition({ posX, posY + (sizeY * 2.f) });
		saveButton.setColor(colors::plusButton, sf::Color::White);
		saveButton.setOutlineColor(sf::Color::Black);
		saveButton.setOutlineThickness(sizeY / 10.f, sizeY / 10.f);
		saveButton.setString("SAVE");
		loadButton.setSize({ sizeX / 2.5f, sizeY });
		loadButton.setPosition({ posX + (sizeX*0.6f), posY + (sizeY * 2.f) });
		loadButton.setString("LOAD");
		loadButton.setColor(colors::minusButton, sf::Color::White);
		loadButton.setOutlineColor(sf::Color::Black);
		loadButton.setOutlineThickness(sizeY / 10.f, sizeY / 10.f);
	}

	void handleEvents(sf::RenderWindow& window, const sf::Event& event) override {
		if (auto* button = event.getIf<sf::Event::MouseButtonPressed>()) {
			if (button->button == sf::Mouse::Button::Left) {
				auto click = window.mapPixelToCoords(sf::Mouse::getPosition(window));
				if (saveButton.isClicked(click)) save();
				else if (loadButton.isClicked(click)) load();
			}
		}
		else if (auto* key = event.getIf<sf::Event::KeyPressed>()) {
			switch (key->code) {
			case sf::Keyboard::Key::Backspace:
				updateString('-'); break;
			case sf::Keyboard::Key::A:
				updateString('a');	break;
			case sf::Keyboard::Key::B:
				updateString('b'); break;
			case sf::Keyboard::Key::C:
				updateString('c'); break;
			case sf::Keyboard::Key::D:
				updateString('d'); break;
			case sf::Keyboard::Key::E:
				updateString('e'); break;
			case sf::Keyboard::Key::F:
				updateString('f'); break;
			case sf::Keyboard::Key::G:
				updateString('g'); break;
			case sf::Keyboard::Key::H:
				updateString('h'); break;
			case sf::Keyboard::Key::I:
				updateString('i'); break;
			case sf::Keyboard::Key::J:
				updateString('j'); break;
			case sf::Keyboard::Key::K:
				updateString('k'); break;
			case sf::Keyboard::Key::L:
				updateString('l'); break;
			case sf::Keyboard::Key::M:
				updateString('m'); break;
			case sf::Keyboard::Key::N:
				updateString('n'); break;
			case sf::Keyboard::Key::O:
				updateString('o'); break;
			case sf::Keyboard::Key::P:
				updateString('p'); break;
			case sf::Keyboard::Key::Q:
				updateString('q'); break;
			case sf::Keyboard::Key::R:
				updateString('r'); break;
			case sf::Keyboard::Key::S:
				updateString('s'); break;
			case sf::Keyboard::Key::T:
				updateString('t'); break;
			case sf::Keyboard::Key::U:
				updateString('u'); break;
			case sf::Keyboard::Key::V:
				updateString('v'); break;
			case sf::Keyboard::Key::W:
				updateString('w'); break;
			case sf::Keyboard::Key::X:
				updateString('x'); break;
			case sf::Keyboard::Key::Y:
				updateString('y'); break;
			case sf::Keyboard::Key::Z:
				updateString('z'); break;
			default:
				break;
			}
		}
	}

	void update(sf::RenderWindow& window) override {
		auto click = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		if (saveButton.isClicked(click)) saveButton.setOutlineColor(sf::Color::White);
		else saveButton.setOutlineColor(sf::Color::Black);
		if (loadButton.isClicked(click)) loadButton.setOutlineColor(sf::Color::White);
		else loadButton.setOutlineColor(sf::Color::Black);
	}

	void draw(sf::RenderTarget& window) override {
		window.draw(background);
		window.draw(box);
		window.draw(text);
		window.draw(message);
		saveButton.draw(window);
		loadButton.draw(window);
		this->drawCommands(window);
	}

	void reset() {
		str.clear();
		updateText();
		updateMessage(messageState::none);
	}
};
#pragma once
#include "mapEditor.h"
#include "trainingEditor.h"
#include "fileEditor.h"
#include "settingsEditor.h"
#include "resources.h"

class baseManager {
public:
	~baseManager() = default;
	virtual bool run() = 0;
};


template <unsigned int width, unsigned int height>
class gameManager : public baseManager {
private:
	//enum
	enum class editorState {
		mapEditor,
		trainingEditor,
		fileEditor,
		settingsEditor
	};

	//atomic data
	std::atomic_flag runned = ATOMIC_FLAG_INIT;

	//data
	tilemap<width, height> map;
	mapEditor<width, height> mapEd;
	trainingEditor<width, height> trainingEd;
	fileEditor<width, height> fileEd;
	settingsEditor<width, height> settingsEd;
	editor<width, height>* currentEditor;
	editorState state;
	
	//sfml
	sf::RenderWindow window;
	sf::View view;
public:
	gameManager(unsigned int windowX, unsigned int windowY, tilemapPreset preset = tilemapPreset::topdown) :
		map(preset),
		window(sf::VideoMode({ windowX, windowY }), "RL-SANDBOX"),
		view({windowX/2.f, windowY/2.f}, {windowX*1.f, windowY*1.f}),
		mapEd({windowX, windowY}, map, width*height), trainingEd({windowX, windowY}, map),
		fileEd({windowX, windowY}, map), settingsEd({windowX, windowY}, map),
		currentEditor(&mapEd), state(editorState::mapEditor){
		window.setFramerateLimit(60);
	}

	bool run() override {
		if (runned.test_and_set()) return false;
		else if (!fonts::initialize()) {
			runned.clear();
			return false;
		}
		settingsEd.initializeButtons();
		fileEd.initializeButtons();
		while (window.isOpen()) {
			while (const std::optional<sf::Event> event = window.pollEvent()) {
				if (event->is<sf::Event::Closed>()) window.close();
				else if (event->is<sf::Event::Resized>()) window.setView(view);
				else if (auto* key = event->getIf<sf::Event::KeyPressed>()) {
					if (key->code == sf::Keyboard::Key::Tab) {
						switch (state) {
						case editorState::mapEditor:
							trainingEd.updateGrid();
							currentEditor = &trainingEd;
							state = editorState::trainingEditor;
							break;
						case editorState::trainingEditor:
							window.setFramerateLimit(60);
							currentEditor = &mapEd;
							state = editorState::mapEditor;
							break;
						case editorState::fileEditor:
							currentEditor = &mapEd;
							state = editorState::mapEditor;
							break;
						case editorState::settingsEditor:
							currentEditor = &mapEd;
							state = editorState::mapEditor;
							break;
						}
					}
					else if (key->code == sf::Keyboard::Key::LShift ||
						key->code == sf::Keyboard::Key::RShift) {
						if (state == editorState::mapEditor) {
							fileEd.reset();
							currentEditor = &fileEd;
							state = editorState::fileEditor;
						}
					}
					else if (key->code == sf::Keyboard::Key::LControl ||
						key->code == sf::Keyboard::Key::RControl) {
						if (state == editorState::mapEditor) {
							settingsEd.updateText();
							currentEditor = &settingsEd;
							state = editorState::settingsEditor;
						}
					}
					else if (key->code == sf::Keyboard::Key::Escape) {
						currentEditor->setCommandsVisibility(!currentEditor->getCommandsVisibility());
					}
					else if (state == editorState::trainingEditor){
						switch (key->code) {
						case sf::Keyboard::Key::Num1:
							window.setFramerateLimit(60);
							break;
						case sf::Keyboard::Key::Num2:
							window.setFramerateLimit(30);
							break;
						case sf::Keyboard::Key::Num3:
							window.setFramerateLimit(20);
							break;
						case sf::Keyboard::Key::Num4:
							window.setFramerateLimit(15);
							break;
						case sf::Keyboard::Key::Num5:
							window.setFramerateLimit(12);
							break;
						case sf::Keyboard::Key::Num6:
							window.setFramerateLimit(10);
							break;
						default:
							break;
						}
					}
				}
				currentEditor->handleEvents(window, *event);
			}
			currentEditor->update(window);
			window.clear();
			currentEditor->draw(window);
			window.display();
		}
		return true;
	}
};
#pragma once
#include "editor.h"
#include "tilemapRenderer.h"
#include "qThreadedLearning.h"

template<unsigned int width, unsigned int height, unsigned int actions = 4>
class trainingEditor : public editor<width, height> {
private:
	thrQAgent<width* height, actions, tilemap<width, height>> agent;
	rewardGrid<width* height> grid;
	tilemap<width, height>& map;
	tilemapRenderer<width, height> renderer;

	std::vector<int> path;
	int index{ 0 };

	int epochs{ width * height };
	int partitions{ 1 + (width * height / 1000) };

public:
	trainingEditor(sf::Vector2u windowSize, tilemap<width, height>& map) 
		: editor<width, height>(windowSize), map(map), renderer(map, windowSize),
		agent(grid, map, 0, width*height/10, 0.1f, 1.f, 0.9f, 1.f-std::pow(0.9, (width+height)/1.5))
	{
		updateGrid();
		this->commands = { "esc = hide commands", "tab = leave training", "1 = normal speed", "2 = 1/2 speed",
		"3 = 1/3 speed", "4 = 1/4 speed", "5 = 1/5 speed"};
	}

	void updateGrid() {
		for (int i = 0; i < width * height; ++i) {
			const auto& t = map.getTile(i);
			if (map.isStartingTile(&t)) agent.setStartingState(i);
			grid.set(i, { map.getReward(&t, -0.1f), map.isReward(&t)});
		}
		stopTraining();
		agent.resetAgent();
		agent.forcePathUpdate();
		path = agent.getPath();
		index = 0;
		agent.train(epochs, partitions);
	}

	void update(sf::RenderWindow& window) override {
		if (++index >= path.size()) {
			index = 0;
			path = agent.getPath();
			agent.train(epochs, partitions);
		}
	}

	void draw(sf::RenderTarget& window) override {
		renderer.drawEnviroment(window);
		renderer.drawAgent(window, path[index]);
		this->drawCommands(window);
	}

	void stopTraining() {
		agent.stopTraining();
	}
};
#pragma once
#include <thread>
#include <mutex>
#include <atomic>
#include "qLearning.h"

template <unsigned int states, unsigned int actions, typename enviroment>
class thrQAgent {
private:
	qAgent<states, actions, enviroment> agent;
	std::thread trainingThread;
	std::mutex mutex;
	std::atomic_flag flag = ATOMIC_FLAG_INIT;
	std::atomic<bool> stopFlag = false;

	std::vector<int> path;
	int trainings = 0;
	
	void update() {
		std::lock_guard<std::mutex> lock(mutex);
		path = agent.getPath();
		trainings = agent.getEpochs();
	}

	void threadedTrain(int totalEpochs, int partitions) {
		int epochs = totalEpochs / partitions;
		for (int i = 0; i < partitions; ++i) {
			if (stopFlag.load()) break;
			agent.train(epochs);
			update();
		}
		flag.clear();
	}

public:
	thrQAgent(const rewardGrid<states>& grid, const enviroment& map, int startingState, int maxSteps,
		float learningRate = 0.1f, float epsilon = 1.f, float discountFactor = 0.9f, float decayRate = 0.999f) :
		agent(grid, map, startingState, maxSteps, learningRate, epsilon, discountFactor, decayRate) {
		path = agent.getPath();
	}
	thrQAgent(const thrQAgent<states, actions, enviroment>& other) :
		agent(other.agent), trainings(other.trainings), path(other.path){}
	thrQAgent<states, actions, enviroment>& operator=(const thrQAgent<states, actions, enviroment>& other) 
	{
		agent = other.agent; trainings = other.trainings; path = other.path; return *this;
	}
	~thrQAgent() {
		stopTraining();
	}

	bool train(int totalEpochs, int partitions) {
		if (flag.test_and_set()) return false;
		if (trainingThread.joinable()) trainingThread.join();
		trainingThread = std::thread(&thrQAgent<states, actions, enviroment>::threadedTrain, this, totalEpochs, partitions);
		return true;
	}

	std::vector<int> getPath() {
		std::lock_guard<std::mutex> lock(mutex);
		return path;
	}

	int getEpochs()  {
		std::lock_guard<std::mutex> lock(mutex);
		return trainings;
	}

	void stopTraining() {
		stopFlag.store(true);
		if (trainingThread.joinable()) trainingThread.join();
		stopFlag.store(false);
	}

	void setStartingState(int newStartingState) {
		std::lock_guard<std::mutex> lock(mutex);
		agent.setStartingState(newStartingState);
	}

	void resetAgent() {
		std::lock_guard<std::mutex> lock(mutex);
		agent.resetAgent();
	}

	void forcePathUpdate() {
		update();
	}
};

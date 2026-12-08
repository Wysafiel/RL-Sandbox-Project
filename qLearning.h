#pragma once
#include <array>
#include <vector>
#include <random>
#include <algorithm>

struct state {
	float reward;
	bool terminal;
};

template <unsigned int states>
class rewardGrid {
private:
	std::array<state, states> rewards;
public:
	rewardGrid(float defaultValue=0.f) {
		std::fill(rewards.begin(), rewards.end(), state{ defaultValue, false });
	}
	const state& get(int index) const {
		return rewards[index];
	}
	void set(int index, state newState) {
		rewards[index] = newState;
	}
};

template <unsigned int states, unsigned int actions>
class qTable {
private:
	std::array<std::array<float, actions>, states> table;
public:
	qTable() {
		for(auto& t : table) std::fill(t.begin(), t.end(), 0.f);
	}

	int argmaxAction(int state) const {
		return static_cast<int>(std::distance(table[state].begin(), 
			std::max_element(table[state].begin(), table[state].end())));
	}

	float maxValue(int state) const {
		return *std::max_element(table[state].begin(), table[state].end());
	}

	float& get(int state, int action) {
		return table[state][action];
	}

};

template <unsigned int states, unsigned int actions, typename enviroment>
class qAgent {
private:
	qTable<states, actions> table;
	const rewardGrid<states>& grid;
	const enviroment& map;

	int startingState;
	int previousState;
	int currentState;
	int currentAction;

	int maxSteps;
	int steps;
	int trainings{ 0 };
	
	float maxLearningRate;
	float maxEpsilon;
	float learningRate;
	float epsilon;
	float discountFactor;
	float decayRate;

	inline static std::random_device rd{};
	std::mt19937 mt{ rd() };
	std::uniform_real_distribution<float> epsDist{ 0.f, 1.f };
	std::uniform_int_distribution<int> actDist{0, actions-1};

	void adjust() {
		const auto& state = grid.get(currentState);
		float bestNext = (state.terminal) ? 0.f : table.maxValue(currentState);
		float target = state.reward + discountFactor * bestNext;
		auto& qValue = table.get(previousState, currentAction);
		qValue += learningRate * (target - qValue);
	}

	void nextState() {
		previousState = currentState;
		currentState = map(currentState, currentAction);
	}

	void nextAction() {
		++steps;
		currentAction = (epsDist(mt) <= epsilon) ? actDist(mt) : table.argmaxAction(currentState);
	}

	bool terminal() {
		const auto& state = grid.get(currentState);
		return (state.terminal || steps >= maxSteps);
	}

	void decay() {
		epsilon *= decayRate;
	}

	void reset() {
		currentState = startingState;
		previousState = startingState;
		currentAction = 0;
		steps = 0;
	}

public:
	qAgent(const rewardGrid<states>& grid, const enviroment& map, int startingState, int maxSteps,
		float learningRate = 0.1f, float epsilon = 1.f, float discountFactor = 0.9f, float decayRate = 0.999f)
		: grid(grid), map(map), startingState(startingState), maxSteps(maxSteps), maxLearningRate(learningRate),
		learningRate(learningRate), maxEpsilon(epsilon), epsilon(epsilon),discountFactor(discountFactor), decayRate(decayRate)	
	{
		reset();
	}

	qAgent(const qAgent<states, actions, enviroment>& other) :
		grid(other.grid), map(other.map), startingState(other.startingState), maxSteps(other.maxSteps), trainings(other.trainings),
		learningRate(other.learningRate), epsilon(other.epsilon), discountFactor(other.discountFactor), decayRate(other.decayRate), 
		table(other.table), maxLearningRate(other.maxLearningRate), maxEpsilon(other.maxEpsilon)
	{
		reset();
	}

	qAgent<states, actions, enviroment>& operator=(const qAgent<states, actions, enviroment>& other) 
	{
		grid = other.grid; map = other.map; startingState = other.startingState; maxSteps = other.maxSteps(); 
		learningRate = other.learningRate; maxLearningRate = other.maxLearningRate; maxEpsilon = other.maxEpsilon;
		epsilon = other.epsilon; discountFactor = other.discountFactor; decayRate = other.decayRate; 
		table = other.table; trainings = other.trainings;
		reset();
	}


	void train(int epochs=1) {
		for (int i = 0; i < epochs; ++i) {
			while (!terminal()) {
				nextAction();
				nextState();
				adjust();
			}
			decay();
			reset();
		}
		trainings += epochs;
	}

	std::vector<int> getPath() {
		std::vector<int> path;
		reset();
		path.push_back(currentState);
		while (!terminal()) {
			nextAction();
			nextState();
			path.push_back(currentState);
		}
		return path;
	}

	int getEpochs() const { return trainings; }
	float getEpsilon() const { return epsilon; }
	qTable<states, actions> getTable() const {
		return table;
	}

	void resetAgent() {
		epsilon = maxEpsilon;
		learningRate = maxLearningRate;
		qTable<states, actions> newTable;
		table = newTable;
	}

	void setStartingState(int newState) {
		startingState = newState;
	}

};
#pragma once
#include <array>
#include <unordered_map>
#include "tile.h"

enum class tilemapPreset {
	platform,
	topdown
};

template <unsigned int width, unsigned int height>
class tilemap {
private:
	std::array<tile, width* height> tiles;
	std::unordered_map<const tile*, float> rewards;
	int up;
	int down;
	int right;
	int left;
	bool gravity;
	const tile* start;

public:
	tilemap(int right = 1, int left = 1, int up = 1, int down = 1, bool gravity = false)
		: up(up), down(down), right(right), left(left), gravity(gravity), start(&tiles[0]) {}

	tilemap(tilemapPreset preset) : start(&tiles[0]){
		switch (preset) {
		case tilemapPreset::platform:
			up = 4;
			down = 0;
			right = left = 1;
			gravity = true;
			fill(width, width * height, { terrain::air });
			if (height > 1) start = &tiles[width];
			break;
		default:
			up = down = right = left = 1;
			gravity = false;
			break;
		}
	}

	tile& getTile(int index) {
		return tiles[index];
	}
	const tile& getTile(int index) const {
		return tiles[index];
	}
	tile* at(int index) {
		if (index < 0 || index >= height * width) return nullptr;
		return &tiles[index];
	}
	const tile* at(int index) const {
		if (index < 0 || index >= height * width) return nullptr;
		return &tiles[index];
	}
	int getIndex(int x, int y) const {
		return y * width + x;
	}
	std::pair<int, int> getCoordinates(int index) const {
		return { index % width, index / width };
	}
	void fill(int start, int end, tile value) {
		std::fill(tiles.begin() + start, tiles.begin() + end, value);
	}

	void setStartingTile(const tile* t) {
		start = t;
	}

	void setReward(const tile* t, float value) {
		rewards[t] = value;
	}

	bool removeReward(const tile* t) {
		if (rewards.find(t) == rewards.end()) return false;
		rewards.erase(t);
		return true;
	}

	bool isStartingTile(const tile* t) const {
		return start == t;
	}

	float getReward(const tile* t, float standard = 0) const {
		if (rewards.find(t) != rewards.end()) return rewards.at(t);
		return standard;
	}

	bool isReward(const tile* t) const {
		return (rewards.find(t) != rewards.end());
	}

	bool getGravityState() const { return gravity; }
	int getUpMovement() const { return up; }
	int getDownMovement() const { return down; }
	int getRightMovement() const { return right; }
	int getLeftMovement() const { return left; }
	void setGravityState(bool newState) { gravity = newState; }
	void setUpMovement(int i) { up = i; }
	void setDownMovement(int i) { down = i; }
	void setRightMovement(int i) { right = i; }
	void setLeftMovement(int i) { left = i; }

	int operator()(int state, int action) const {
		auto [x, y] = getCoordinates(state);
		switch (action) {
		case 0:
			for (int i = 0; i < right; ++i) {
				if (const auto* t = at(getIndex(++x, y))) {
					if (x == width - 1) break;
					else if (!t->isCrossable()) break;
					else if (gravity) if (t->isSolid()) break;
				}
				else break;
			}
			break;
		case 1:
			for (int i = 0; i < left; ++i) {
				if (const auto* t = at(getIndex(--x, y))) {
					if (x == 0) break;
					else if (!t->isCrossable()) break;
					else if (gravity) if (t->isSolid()) break;
				}
				else break;
			}
			break;
		case 2:
			if (gravity) {
				if (const auto* tBelow = at(getIndex(x, y - 1))) {
					if (!tBelow->isSolid()) break;
				}
				else break;
			}
			for (int i = 0; i < up; ++i) {
				if (const auto* t = at(getIndex(x, ++y))) {
					if (y == height - 1) break;
					else if (!t->isCrossable()) break;
					else if (gravity) if (t->isSolid()) break;
				}
				else break;
			}
			break;
		case 3:
			for (int i = 0; i < down; ++i) {
				if (const auto* t = at(getIndex(x, --y))) {
					if (y == 0) break;
					else if (!t->isCrossable()) break;
					else if (gravity) if (t->isSolid()) break;
				}
				else break;
			}
			break;
		default:
			break;
		}
		if (gravity) {
			if (const auto* tBelow = at(getIndex(x, y - 1))) if (tBelow->gravityApply()) --y;
			if (const auto* tBelow = at(state - width)) if (tBelow->gravityApply()) state -= width;
		}
		if (x < 0 || x >= width || y < 0 || y >= height) return state;
		else if (!getTile(getIndex(x, y)).isCrossable()) return state;
		else if (gravity) if (getTile(getIndex(x, y)).isSolid()) return state;
		return getIndex(x, y);
	}
};
#pragma once

enum class terrain {
	grass,
	air,
	water,
	stone
};

struct tile {
private:
	bool solid;
	bool crossable;
	bool gravity;
	terrain type;
public:
	tile(terrain type = terrain::grass) {
		setType(type);
	}

	terrain getType() const { return type; }
	bool isSolid() const { return solid; }
	bool isCrossable() const { return crossable; }
	bool gravityApply() const { return gravity; }

	void setType(terrain newType) {
		type = newType;
		solid = true;
		crossable = true;
		gravity = false;
		switch (type) {
			case terrain::air:
				gravity = true;
				solid = false;
				break;
			case terrain::stone:
				crossable = false;
				break;
			case terrain::water:
				crossable = false;
				solid = false;
				break;
			default:
				break;
		}
	}
};
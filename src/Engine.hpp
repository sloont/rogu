#ifndef ENGINE_HPP
#define ENGINE_HPP
#include "main.hpp"

class Actor;
class Map;

class Engine {
	bool computeFov = false;

public:
	enum GameStatus {
		STARTUP,
		IDLE,
		NEW_TURN,
		VICTORY,
		DEFEAT
	} game_status;

	struct Mouse {
		// cell coordinates
		int c_x;
		int c_y;
	} mouse{};

	std::vector<Actor *> actors;
	Actor *player;
	Map *map;

	bool running;
	int fovRadius;
	int screen_width;
	int screen_height;
	Gui *gui;
	uint32_t last_key = 0;

	Engine(int screen_width, int screen_height);
	~Engine();

	void sendToBack(Actor *actor);
	[[nodiscard]] Actor *getClosestMonster(int x, int y, float range) const;
	[[nodiscard]] Actor *getActor(int x, int y) const;
	bool pickATile(int *x, int *y, float max_range = 0.0f) const;

	void init();
	void load();
	void save();
	void update();
	void render() const;

	static void setMouseCellCoords(double x, double y);
};

extern Engine engine;

#endif //ENGINE_HPP

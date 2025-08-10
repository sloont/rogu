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

  std::vector<Actor *> actors;
  Actor *player;
  Map *map;

  bool running;
  int fovRadius;
  int screen_width;
  int screen_height;
  uint32_t last_key = 0;

  Engine(int screen_width, int screen_height);
  ~Engine();

  void sendToBack(Actor *actor);
  void update();
  void render() const;
};

extern Engine engine;

#endif //ENGINE_HPP

#ifndef ENGINE_HPP
#define ENGINE_HPP
#include "libtcod.hpp"

class Actor;
class Map;

class Engine {
public:
  std::vector<Actor *> actors;
  Actor *player;
  Actor *npc;
  Map *map;
  bool running;

  Engine();
  ~Engine();

  void update();
  void render();
};

extern Engine engine;

#endif //ENGINE_HPP

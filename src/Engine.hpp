#ifndef ENGINE_HPP
#define ENGINE_HPP
#include "libtcod.hpp"

class Actor;
class Map;

class Engine {
public:
  std::vector<Actor *> actors;
  Actor *player;
  Map *map;
  bool running;

  Engine();
  ~Engine();

  void update();
  void render() const;
};

extern Engine engine;

#endif //ENGINE_HPP

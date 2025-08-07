#ifndef ACTOR_HPP
#define ACTOR_HPP
#include <libtcod/color.hpp>

static constexpr int MAX_NAME_LENGTH = 15;
class Actor {
public:
  int x, y; // positions on map
  int ch; // ascii char code
  TCOD_ColorRGB color;
  char name[MAX_NAME_LENGTH]{}; // the actor's name

  Actor(int x, int y, int ch, const char *name, const TCOD_ColorRGB &color);

  bool moveOrAttack(int x, int y);
  void update();
  void render() const;
};

#endif //ACTOR_HPP

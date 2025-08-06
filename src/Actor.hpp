//
// Created by colin on 8/4/2025.
//

#ifndef ACTOR_HPP
#define ACTOR_HPP
#include <libtcod/color.hpp>

class Actor {
public:
  int x, y; // positions on map
  int ch; // ascii char code
  TCOD_ColorRGB color;

  Actor(int x, int y, int ch, const TCOD_ColorRGB &color);

  void render() const;
};

#endif //ACTOR_HPP

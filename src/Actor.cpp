#include "Actor.hpp"

#include <iostream>

#include "libtcod.hpp"

extern tcod::Console g_console;

Actor::Actor(int x, int y, int ch, const TCOD_ColorRGB& color)
   : x(x),
     y(y),
     ch(ch),
     color(color)
{
}

void Actor::render() const {
  g_console.at({x, y}).ch = ch;
  g_console.at({x, y}).fg = color;
}


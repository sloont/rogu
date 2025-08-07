#include "Actor.hpp"
#include "libtcod.hpp"

extern tcod::Console g_console;

Actor::Actor(const int x, const int y, const int ch, const TCOD_ColorRGB &color)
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


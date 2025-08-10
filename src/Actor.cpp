#include "main.hpp"

extern tcod::Console g_console;

Actor::Actor(const int x, const int y, const int ch, const char *name, const TCOD_ColorRGB &color)
   : x(x),
     y(y),
     ch(ch),
     color(color),
	 blocks(true),
	 attacker(nullptr),
	 destructible(nullptr),
	 ai(nullptr)
{
	strcpy_s(this->name, name);
}

void Actor::update()
{
	if (ai)
		ai->update(this);
}

void Actor::render() const {
  g_console.at({x, y}).ch = ch;
  g_console.at({x, y}).fg = color;
}


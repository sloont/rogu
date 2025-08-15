#include "main.hpp"

Actor::Actor(const int x, const int y, const int ch, const char *name, const TCOD_ColorRGB &color)
   : x(x),
     y(y),
     ch(ch),
     color(color),
	 blocks(true),
	 attacker(nullptr),
	 destructible(nullptr),
	 ai(nullptr),
	 pickable(nullptr),
	 container(nullptr)
{
	strcpy_s(this->name, name);
}

Actor::~Actor()
{
	// deleting null pointer has no effect
	delete attacker;
	delete destructible;
	delete ai;
	delete pickable;
	delete container;
}

// todo
// implement math.c/cpp with among others a sqrt table
// we will be using this a lot
float Actor::getDistance(const int cx, const int cy) const
{
	const auto dx = static_cast<float>(x - cx);
	const auto dy = static_cast<float>(y - cy);
	return sqrtf(dx * dx + dy * dy);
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


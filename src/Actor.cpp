#include "libtcod.hpp"
#include "Actor.hpp"
#include "Map.hpp"
#include "Engine.hpp"

extern tcod::Console g_console;

Actor::Actor(const int x, const int y, const int ch, const char *name, const TCOD_ColorRGB &color)
   : x(x),
     y(y),
     ch(ch),
     color(color)
{
	strcpy_s(this->name, name);
}

bool Actor::moveOrAttack(int x, int y)
{
	if (engine.map->isWall(x, y))
		return false;

	if (std::none_of(
		engine.actors.begin(),
		engine.actors.end(),
		[x, y](const Actor *actor) {
			if (actor->x == x && actor->y == y) {
				printf("The %s laughs at your puny effors to attack him!\n", actor->name);
				return true;
			}
			return false;
		}
	)) {
		// we can move
		this->x = x;
		this->y = y;
		return true;
	}
	// we collided with an Actor
	return false;
}


void Actor::update()
{
	printf("The %s growls!\n", name);
}

void Actor::render() const {
  g_console.at({x, y}).ch = ch;
  g_console.at({x, y}).fg = color;
}


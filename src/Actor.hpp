#ifndef ACTOR_HPP
#define ACTOR_HPP

#include "main.hpp"

constexpr int MAX_NAME_LENGTH = 64;

class Actor final : public Persistent
{
public:
	int x;
	int y; // positions on map
	int ch; // ascii char code
	TCOD_ColorRGB color;
	char name[MAX_NAME_LENGTH]{}; // the actor's name
	bool blocks; // can we walk on this actor

	Attacker *attacker; // something that deals damage
	Destructible *destructible; // something that can be damaged
	Ai *ai; // something self-updating
	Pickable *pickable; // something that can be picked up and used
	Container *container; // something that can contain actors

	Actor(int x, int y, int ch, const char *name, const TCOD_ColorRGB &color);
	~Actor() override;

	[[nodiscard]] float getDistance(int cx, int cy) const;

	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;
	void update();
	void render() const;
};

#endif //ACTOR_HPP

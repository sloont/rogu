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

void Actor::load(TCODZip &zip)
{
	x = zip.getInt();
	y = zip.getInt();
	ch = zip.getInt();

	const auto c = zip.getColor();
	color = TCOD_ColorRGB{c.r, c.g, c.b};

	strcpy_s(this->name, zip.getString());

	blocks = zip.getInt();

	const bool has_attacker = zip.getInt();
	const bool has_destructible = zip.getInt();
	const bool has_ai = zip.getInt();
	const bool has_pickable = zip.getInt();
	const bool has_container = zip.getInt();

	if (has_attacker)
	{
		attacker = new Attacker(0.0f);
		attacker->load(zip);
	}

	if (has_destructible)
	{
		destructible = Destructible::create(zip);
	}

	if (has_ai)
	{
		ai = Ai::create(zip);
	}

	if (has_pickable)
	{
		pickable = Pickable::create(zip);
	}

	if (has_container)
	{
		container = new Container(0);
		container->load(zip);
	}
}

void Actor::save(TCODZip &zip)
{
	zip.putInt(x);
	zip.putInt(y);
	zip.putInt(ch);

	const auto c = TCODColor{color.r, color.g, color.b};
	zip.putColor(&c);

	zip.putString(name);
	zip.putInt(blocks);

	zip.putInt(attacker != nullptr);
	zip.putInt(destructible != nullptr);
	zip.putInt(ai != nullptr);
	zip.putInt(pickable != nullptr);
	zip.putInt(container != nullptr);

	if (attacker) attacker->save(zip);
	if (destructible) destructible->save(zip);
	if (ai) ai->save(zip);
	if (pickable) pickable->save(zip);
	if (container) container->save(zip);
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


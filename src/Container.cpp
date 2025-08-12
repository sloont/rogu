#include "main.hpp"

Container::Container(const int size)
	: size(size)
{
}

Container::~Container() {
	for (const auto actor: inventory)
		delete actor;
}

bool Container::add(Actor *actor)
{
	if (size > 0 && inventory.size() >= size)
		// inventory full
		return false;

	inventory.emplace_back(actor);
	return true;
}

void Container::remove(const Actor *actor)
{
	if (const auto found = std::find(inventory.begin(), inventory.end(), actor);
		found != inventory.end()
	)
		inventory.erase(found);
}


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

	inventory.push_back(actor);
	return true;
}

void Container::remove(const Actor *actor)
{
	if (const auto found = std::find(inventory.begin(), inventory.end(), actor);
		found != inventory.end()
	)
		inventory.erase(found);
}

void Container::load(TCODZip &zip)
{
	size = zip.getInt();
	int n_actors = zip.getInt();

	while (n_actors > 0)
	{
		auto actor = new Actor(0, 0, 0, nullptr, WHITE);
		inventory.push_back(actor);
		actor->load(zip);
		n_actors--;
	}
}

void Container::save(TCODZip &zip)
{
	zip.putInt(size);
	zip.putInt(static_cast<int>(inventory.size()));

	for (const auto actor: inventory)
		actor->save(zip);
}



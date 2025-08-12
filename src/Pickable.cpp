#include "main.hpp"

bool Pickable::pick(Actor *owner, const Actor *wearer)
{
	if (wearer->container && wearer->container->add(owner)) {
		if (
			const auto actor = std::find(engine.actors.begin(), engine.actors.end(), owner);
			actor != engine.actors.end()
		) {
			engine.actors.erase(actor);

			return true;
		}
	}
	return false;
}

bool Pickable::use(Actor *owner, Actor *wearer)
{
	if (wearer->container) {
		wearer->container->remove(owner);
		delete owner;

		return true;
	}

	return false;
}

Healer::Healer(const float amount)
	: amount(amount)
{
}

bool Healer::use(Actor *owner, Actor *wearer)
{
	if (wearer->destructible) {
		if (
			const float amount_healed = wearer->destructible->heal(amount);
			amount_healed > 0
		)
			return Pickable::use(owner, wearer);
	}

	return false;
}

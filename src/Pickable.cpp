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

// todo
// gui messages for using health potions are not working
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

LightningBolt::LightningBolt(const float range, const float damage)
	: range(range),
	  damage(damage)
{
}

bool LightningBolt::use(Actor *owner, Actor *wearer)
{
	Actor *closest_monster = engine.getClosestMonster(wearer->x, wearer->y, range);

	if (!closest_monster) {
		engine.gui->message(
			LIGHT_GREY,
			"No enemy is close enough to strike."
		);

		return false;
	}

	engine.gui->message(
		LIGHT_BLUE,
		"A lightning bolt strikes the %s with a loud thunder!\n"
		"The damage is %g hit points.", closest_monster->name, damage
	);

	closest_monster->destructible->takeDamage(closest_monster, damage);

	return Pickable::use(owner, wearer);
}

Fireball::Fireball(const float range, const float damage)
	: LightningBolt(range, damage)
{
}

bool Fireball::use(Actor *owner, Actor *wearer)
{
	engine.gui->message(
		CYAN,
		"Left-click a target tile for the fireball,\nor right-click to cancel."
	);

	int x, y;

	if (!engine.pickATile(&x, &y))
		return false;

	// burn everything in range (including player)
	engine.gui->message(
		ORANGE,
		"The fireball explodes, burning everything within %g tiles!", range
	);

	for (const auto actor: engine.actors) {
		if (
			actor->destructible &&
		   !actor->destructible->isDead() &&
			actor->getDistance(x, y) <= range
		) {
			engine.gui->message(
				ORANGE,
				"The %s is burned for %g hit points.", actor->name, damage
			);
			actor->destructible->takeDamage(actor, damage);
		}
	}

	return Pickable::use(owner, wearer);
}




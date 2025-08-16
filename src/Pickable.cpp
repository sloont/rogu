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

Pickable *Pickable::create(TCODZip &zip)
{
	const auto type = static_cast<PickableType>(zip.getInt());
	Pickable *pickable = nullptr;

	switch (type)
	{
		case HEALER: pickable = new Healer(0); break;
		case LIGHTNING_BOLT: pickable = new LightningBolt(0, 0); break;
		case FIREBALL: pickable = new Fireball(0, 0); break;
		case CONFUSER: pickable = new Confuser(0, 0); break;
		default: return pickable;
	}

	pickable->load(zip);
	return pickable;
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
// gui messages for using health potions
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

void Healer::load(TCODZip &zip)
{
	amount = zip.getFloat();
}

void Healer::save(TCODZip &zip)
{
	zip.putInt(HEALER);
	zip.putFloat(amount);
}

void LightningBolt::load(TCODZip &zip)
{
	range = zip.getFloat();
	damage = zip.getFloat();
}

void LightningBolt::save(TCODZip &zip)
{
	zip.putInt(LIGHTNING_BOLT);
	zip.putFloat(range);
	zip.putFloat(damage);
}

// todo
// when Fireball is changed to not inherit from Lightning, it will need load
// void Fireball::load(TCODZip &zip){}

void Fireball::save(TCODZip &zip)
{
	zip.putInt(FIREBALL);
	zip.putFloat(range);
	zip.putFloat(damage);
}

void Confuser::load(TCODZip &zip)
{
	n_turns = zip.getInt();
	range = zip.getFloat();
}

void Confuser::save(TCODZip &zip)
{
	zip.putInt(CONFUSER);
	zip.putInt(n_turns);
	zip.putFloat(range);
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
	// todo
	// this is not range, this is aoe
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

Confuser::Confuser(const int n_turns, const float range)
	: n_turns(n_turns),
	  range(range)
{
}

bool Confuser::use(Actor *owner, Actor *wearer)
{
	engine.gui->message(
		TURQUOISE,
		"Left-click an enemy to confuse it,\nor right-click to cancel."
	);

	int x;
	int y;

	if (!engine.pickATile(&x, &y, range))
		return false;

	auto *actor = engine.getActor(x, y);

	if (!actor)
		return false;

	// confuse the monster for n_turns
	const auto confusedAi = new ConfusedMonsterAi(n_turns, actor->ai);
	actor->ai = confusedAi;

	engine.gui->message(
		DESATURATED_GREEN,
		"The eyes of the %s look vacant,\nas it starts to stumble around.", actor->name
	);

	return Pickable::use(owner, wearer);
}

bool Pickable::drop(Actor *owner, Actor *wearer)
{
	if (wearer->container) {
		wearer->container->remove(owner);
		engine.actors.emplace_back(owner);
		owner->x = wearer->x;
		owner->y = wearer->y;

		engine.gui->message(
			LIGHT_GREY,
			"%s drops a %s.", wearer->name, owner->name
		);

		return true;
	}

	return false;
}





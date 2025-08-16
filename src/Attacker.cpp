#include <stdio.h>
#include "main.hpp"

Attacker::Attacker(const float power)
	: power(power)
{
}

void Attacker::attack(Actor *owner, Actor *target) const {
	if (target->destructible && !target->destructible->isDead()) {
		if (power - target->destructible->defense > 0) {
			engine.gui->message(
				LIGHT_GREY,
				"%s attacks %s for %g hit points.",
				owner->name,
				target->name,
				power - target->destructible->defense
			);
			// it looks like we are taking defense away from attack power twice
			// explains why it feels like my hp is not going down
			// target->destructible->takeDamage(target, power - target->destructible->defense);
			target->destructible->takeDamage(target, power);
		}
		else {
			engine.gui->message(
				LIGHT_GREY,
				"%s attacks %s but it has no effect.",
				owner->name,
				target->name
			);
		}
	}
	else {
		engine.gui->message(
			LIGHT_GREY,
			"%s attacks %s in vain.",
			owner->name,
			target->name
		);
	}
}

void Attacker::load(TCODZip &zip)
{
	power = zip.getFloat();
}

void Attacker::save(TCODZip &zip)
{
	zip.putFloat(power);
}

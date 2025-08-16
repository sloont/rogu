#include "main.hpp"

Destructible::Destructible(const float max_hp, const float defense, const char *corpse_name)
	: max_hp(max_hp),
	  hp(max_hp),
	  defense(defense)
{
	strcpy_s(this->corpse_name, corpse_name);
}

float Destructible::takeDamage(Actor *owner, float damage)
{
	damage -= defense;

	if (damage > 0) {
		hp -= damage;

		if (hp <= 0)
			die(owner);
	}
	else {
		damage = 0;
	}

	return damage;
}

float Destructible::heal(float amount)
{
	hp += amount;

	if (hp > max_hp) {
		amount -= hp - max_hp;
		hp = max_hp;
	}

	return amount;
}


void Destructible::die(Actor *owner)
{
	// transform the actor into a corpse
	owner->ch='%';
	owner->color = DARK_RED;
	strcpy_s(owner->name, corpse_name);
	owner->blocks = false;
	// make sure corpses are drawn before living actors
	engine.sendToBack(owner);
}

Destructible *Destructible::create(TCODZip &zip)
{
	const auto type = static_cast<DestructibleType>(zip.getInt());
	Destructible *destructible = nullptr;

	switch (type)
	{
		case MONSTER: destructible = new MonsterDestructible(0, 0, nullptr); break;
		case PLAYER: destructible = new PlayerDestructible(0, 0, nullptr); break;
		default: return destructible;
	}

	destructible->load(zip);

	return destructible;
}


void Destructible::load(TCODZip &zip)
{
	max_hp = zip.getFloat();
	hp = zip.getFloat();
	defense = zip.getFloat();
	strcpy_s(this->corpse_name, zip.getString());
}

void Destructible::save(TCODZip &zip)
{
	zip.putFloat(max_hp);
	zip.putFloat(hp);
	zip.putFloat(defense);
	zip.putString(corpse_name);
}

MonsterDestructible::MonsterDestructible(const float max_hp, const float defense, const char *corpse_name)
	: Destructible(max_hp, defense, corpse_name)
{
}

PlayerDestructible::PlayerDestructible(const float max_hp, const float defense, const char *corpse_name)
	: Destructible(max_hp, defense, corpse_name)
{
}

void MonsterDestructible::die(Actor *owner)
{
	// transform it into a corpse
	// it doesn't block, can't be attacked, and doesn't move
	engine.gui->message(LIGHT_GREY, "%s is dead", owner->name);
	Destructible::die(owner);
}

void PlayerDestructible::die(Actor *owner)
{
	engine.gui->message(RED, "You died.");
	Destructible::die(owner);
	engine.game_status = Engine::DEFEAT;
}

void MonsterDestructible::save(TCODZip &zip)
{
	zip.putInt(MONSTER);
	Destructible::save(zip);
}

void PlayerDestructible::save(TCODZip &zip)
{
	zip.putInt(PLAYER);
	Destructible::save(zip);
}






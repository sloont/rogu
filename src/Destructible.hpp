#ifndef DESTRUCTIBLE_HPP
#define DESTRUCTIBLE_HPP

#include "main.hpp"

constexpr int MAX_CORPSE_NAME_LENGTH = 64;

class Destructible : public Persistent
{
public:
	float max_hp; // maximum health points
	float hp; // current health points
	float defense; // hit points deflected
	char corpse_name[MAX_CORPSE_NAME_LENGTH]{}; // the actor's name once destroyed

	Destructible(float max_hp, float defense, const char *corpse_name);
	~Destructible() override = default;

	[[nodiscard]] bool isDead() const
	{
		return hp <= 0;
	}

	float takeDamage(Actor *owner, float damage);
	float heal(float amount);
	virtual void die(Actor *owner);

	static Destructible *create(TCODZip &zip);
	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;

protected:
	enum DestructibleType
	{
		MONSTER, PLAYER
	};
};

class MonsterDestructible final : public Destructible
{
public:
	MonsterDestructible(float max_hp, float defense, const char *corpse_name);
	void die(Actor *owner) override;

	void save(TCODZip &zip) override;
};

class PlayerDestructible final : public Destructible
{
public:
	PlayerDestructible(float max_hp, float defense, const char *corpse_name);
	void die(Actor *owner) override;

	void save(TCODZip &zip) override;
};

#endif //DESTRUCTIBLE_HPP

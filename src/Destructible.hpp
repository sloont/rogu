#ifndef DESTRUCTIBLE_HPP
#define DESTRUCTIBLE_HPP

class Destructible {
public:
	float max_hp; // maximum health points
	float hp; // current health points
	float defense; // hit points deflected
	const char *corpse_name; // the actor's name once destroyed

	Destructible(float max_hp, float defense, const char *corpse_name);
	virtual ~Destructible() = default;

	[[nodiscard]] bool isDead() const
	{
		return hp <= 0;
	}

	float takeDamage(Actor *owner, float damage);
	float heal(float amount);
	virtual void die(Actor *owner);
};

class MonsterDestructible final : public Destructible
{
public:
	MonsterDestructible(float max_hp, float defense, const char *corpse_name);
	void die(Actor *owner) override;
};

class PlayerDestructible final : public Destructible
{
public:
	PlayerDestructible(float max_hp, float defense, const char *corpse_name);
	void die(Actor *owner) override;
};

#endif //DESTRUCTIBLE_HPP

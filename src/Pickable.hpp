#ifndef PICKABLE_HPP
#define PICKABLE_HPP

#include "main.hpp"

class Pickable : public Persistent
{
public:
	~Pickable() override = default;

	bool pick(Actor *owner, const Actor *wearer);
	virtual bool use(Actor *owner, Actor *wearer);
	bool drop(Actor *owner, Actor *wearer);
	static Pickable *create(TCODZip &zip);

protected:
	enum PickableType
	{
		HEALER, LIGHTNING_BOLT, FIREBALL, CONFUSER
	};
};

class Healer final : public Pickable {
public:
	float amount; // how many hp can this heal

	explicit Healer(float amount);

	bool use(Actor *owner, Actor *wearer) override;
	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;
};

class LightningBolt : public Pickable {
public:
	float range;
	float damage;

	LightningBolt(float range, float damage);

	bool use(Actor *owner, Actor *wearer) override;
	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;
};

class Fireball final : public LightningBolt {
public:
	Fireball(float range, float damage);

	bool use(Actor *owner, Actor *wearer) override;
	void save(TCODZip &zip) override;
};

class Confuser final : public Pickable {
public:
	int n_turns;
	float range;

	Confuser(int n_turns, float range);

	bool use(Actor *owner, Actor *wearer) override;
	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;
};

#endif //PICKABLE_HPP

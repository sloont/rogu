#ifndef ATTACKER_HPP
#define ATTACKER_HPP

#include "main.hpp"

class Attacker final : public Persistent
{
public:
	float power; // hit points given

	explicit Attacker(float power);
	void attack(Actor *owner, Actor *target) const;
	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;
};

#endif //ATTACKER_HPP

#ifndef ATTACKER_HPP
#define ATTACKER_HPP

#include "main.hpp"

class Attacker
{
public:
	float power; // hit points given

	explicit Attacker(float power);
	void attack(Actor *owner, Actor *target) const;
};

#endif //ATTACKER_HPP

#ifndef PICKABLE_HPP
#define PICKABLE_HPP

#include "main.hpp"

class Pickable {
public:
	virtual ~Pickable() = default;

	bool pick(Actor *owner, const Actor *wearer);
	virtual bool use(Actor *owner, Actor *wearer);
};

class Healer final : public Pickable {
public:
	float amount; // how many hp can this heal

	explicit Healer(float amount);
	bool use(Actor *owner, Actor *wearer) override;
};

#endif //PICKABLE_HPP

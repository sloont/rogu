#ifndef CONTAINER_HPP
#define CONTAINER_HPP
#include <vector>

class Container final: public Persistent
{
public:
	int size; // maximum number of actors. 0 = unlimited
	std::vector<Actor *> inventory;

	explicit Container(int size);
	~Container() override;

	bool add(Actor *actor);
	void remove(const Actor *actor);

	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;
};

#endif //CONTAINER_HPP

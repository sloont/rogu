#ifndef CONTAINER_HPP
#define CONTAINER_HPP
#include <vector>

class Container {
public:
	int size; // maximum number of actors. 0 = unlimited
	std::vector<Actor *> inventory;

	explicit Container(int size);
	~Container();

	bool add(Actor *actor);
	void remove(const Actor *actor);
};

#endif //CONTAINER_HPP

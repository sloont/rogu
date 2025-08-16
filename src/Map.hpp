#ifndef MAP_HPP
#define MAP_HPP
#include "main.hpp"

struct Tile {
	bool canWalk; // can we walk through this tile?
	bool explored; // has the player already seen this tile?

	Tile()
	: canWalk(false),
	  explored(false)
	{
	}
};

class Map;
class BspListener final : public ITCODBspCallback
{
	Map &map; // a map to dig
	int roomNum; // room number
	int last_x{}, last_y{}; // center of the last room

public:
	explicit BspListener(Map &map);
	bool visitNode(TCODBsp *node, void *userData) override;
};

class Map final : public Persistent
{
public:
	const int width;
	const int height;

	Map(int width, int height);
	~Map() override;

	[[nodiscard]] bool isWall(int x, int y) const;
	[[nodiscard]] bool canWalk(int x, int y) const;
	[[nodiscard]] bool isInFov(int x, int y) const;
	[[nodiscard]] bool isExplored(int x, int y) const;

	void addMonster(int x, int y) const;
	void addItem(int x, int y) const;
	void computeFov() const;

	void init(bool with_actors);
	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;
	void render() const;

protected:
	Tile *tiles;
	TCODMap *map;
	long seed;
	TCODRandom *rng;
	friend class BspListener;

	void dig(int x1, int y1, int x2, int y2) const;
	void createRoom(bool first, int x1, int y1, int x2, int y2, bool with_actors) const;
	void setWall(int x, int y) const;
};

#endif //MAP_HPP

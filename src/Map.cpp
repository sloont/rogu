#include "main.hpp"

static constexpr int ROOM_MAX_SIZE = 12;
static constexpr int ROOM_MIN_SIZE = 6;

static constexpr int MAX_ROOM_MONSTERS = 3;
static constexpr int MAX_ROOM_ITEMS = 10;

BspListener::BspListener(Map &map)
	: map(map),
	  roomNum(0)
{
}

bool BspListener::visitNode(TCODBsp *node, void *userData)
{
	if (node->isLeaf()) {
		//dig a room
		const int w = map.rng->getInt(ROOM_MIN_SIZE, node->w - 2);
		const int h = map.rng->getInt(ROOM_MIN_SIZE, node->h - 2);
		const int x = map.rng->getInt(node->x + 1, node->x + node->w - w - 1);
		const int y = map.rng->getInt(node->y + 1, node->y + node->h - h - 1);

		const auto with_actors = static_cast<bool>(userData);

		map.createRoom(
			roomNum == 0,
			x,
			y,
			x + w - 1,
			y + h - 1,
			with_actors
		);

		if (roomNum != 0) {
			// dig a corridor from the last room
			map.dig(last_x, last_y, x + w / 2, last_y);
			map.dig(x + w / 2, last_y, x + w / 2, y + h / 2);
		}

		last_x = x + w / 2;
		last_y = y + h / 2;
		roomNum++;
	}

	return true;
};

Map::Map(const int width, const int height)
	: width(width),
	  height(height),
	  tiles(nullptr),
	  map(nullptr),
	  rng(nullptr)
{
	seed = TCODRandom::getInstance()->getInt(0, 0x7FFFFFFF);
}

Map::~Map()
{
	delete [] tiles;
	delete map;
}

bool Map::isWall(const int x, const int y) const
{
	return !map->isWalkable(x, y);
}

bool Map::canWalk(const int x, const int y) const
{
	if (isWall(x, y))
		return false;

	for (const auto actor: engine.actors) {
		if (
			actor->blocks
			&& actor->x == x
			&& actor->y == y
		)
			return false;
	}

	return true;
}


bool Map::isInFov(const int x, const int y) const
{
	if (x < 0 || x >= width || y < 0 || y >= height)
		return false;

	if (map->isInFov(x, y)) {
		tiles[x + y * width ].explored = true;

		return true;
	}

	return false;
}

bool Map::isExplored(const int x, const int y) const
{
	return tiles[ x + y * width ].explored;
}

void Map::addMonster(const int x, const int y) const
{
	if (rng->getInt(0, 100) < 80) {
		//create an orc
		const auto orc = new Actor(
			x, y,
			'o', "orc",
			DESATURATED_GREEN
		);

		orc->destructible = new MonsterDestructible(10, 0, "dead orc");
		orc->attacker = new Attacker(3);
		orc->ai = new MonsterAi();
		engine.actors.push_back(orc);

	}
	else {
		// create a troll
		const auto troll = new Actor(
			x, y,
			'T', "troll",
			DARKER_GREEN
		);

		troll->destructible = new MonsterDestructible(16, 1, "troll carcass");
		troll->attacker = new Attacker(4);
		troll->ai = new MonsterAi();
		engine.actors.push_back(troll);


	}

}

void Map::addItem(const int x, const int y) const
{
	if (const int dice = rng->getInt(0, 100); dice < 70) {
		// create a health potion
		auto *health_potion = new Actor(
			x, y,
			'!', "health potion",
			VIOLET
		);

		health_potion->blocks = false;
		health_potion->pickable = new Healer(4);

		engine.actors.emplace_back(health_potion);
	}
	else if (dice < 70 + 10) {
		// create a scroll of lightning bolt
		const auto scroll = new Actor(
			x, y,
			'#', "scroll of lightning bolt",
			LIGHT_YELLOW
		);

		scroll->blocks = false;
		scroll->pickable = new LightningBolt(5, 20);
		engine.actors.push_back(scroll);
	}
	// todo
	// a more readable system for spawn rates
	else if (dice < 70 + 10 + 10) {
		// create a scroll of fireball
		const auto scroll = new Actor(
			x, y,
			'#', "scroll of fireball",
			LIGHT_YELLOW
		);

		scroll->blocks = false;
		scroll->pickable = new Fireball(3, 12);
		engine.actors.push_back(scroll);
	}
	else {
		// create a scroll of confusion
		const auto scroll = new Actor(
			x, y,
			'#', "scroll of confusion",
			LIGHT_YELLOW
		);

		scroll->blocks = false;
		scroll->pickable = new Confuser(10, 8);
		engine.actors.push_back(scroll);
	}
}

void Map::computeFov() const {
	map->computeFov(
		engine.player->x,
		engine.player->y,
		engine.fovRadius
	);
}

void Map::dig(int x1, int y1, int x2, int y2) const {
	if (x2 < x1)
		std::swap(x1, x2);

	if (y2 < y1)
		std::swap(y1, y2);

	for (int tile_x = x1; tile_x <= x2; tile_x++)
		for (int tile_y = y1; tile_y <= y2; tile_y++)
			map->setProperties(tile_x, tile_y, true, true);
}

void Map::createRoom(
	const bool first,
	const int x1,
	const int y1,
	const int x2,
	const int y2,
	bool with_actors
) const {
	dig(x1, y1, x2, y2);

	if (!with_actors) return;

	if (first) {
		// put the player in the first room
		engine.player->x = (x1 + x2) / 2;
		engine.player->y = (y1 + y2) / 2;
	}
	else {
		int n_monsters = rng->getInt(0, MAX_ROOM_MONSTERS);

		while (n_monsters > 0) {
			const int x = rng->getInt(x1, x2);
			const int y = rng->getInt(y1, y2);

			if (canWalk(x, y))
				addMonster(x, y);

			n_monsters--;
		}

		// add items
		int n_items = rng ->getInt(0, MAX_ROOM_ITEMS);

		while (n_items > 0) {
			const int x = rng->getInt(x1, x2);
			const int y = rng->getInt(y1, y2);

			if (canWalk(x, y))
				addItem(x,y);

			n_items--;
		}
	}
}


void Map::setWall(const int x, const int y) const {
	tiles[ x + y * width ].canWalk = false;
}

void Map::init(bool with_actors)
{
	rng = new TCODRandom(seed, TCOD_RNG_CMWC);
	tiles = new Tile[width * height];
	map = new TCODMap(width, height);

	TCODBsp bsp(0, 0, width, height);

	bsp.splitRecursive(
		nullptr,
		8,
		ROOM_MAX_SIZE,
		ROOM_MAX_SIZE,
		1.5f,
		1.5f
	);
	BspListener listener(*this);
	bsp.traverseInvertedLevelOrder(&listener, (void *)with_actors);
}

void Map::load(TCODZip &zip)
{
	seed = zip.getInt();
	init(false);
}

void Map::save(TCODZip &zip)
{
	zip.putInt(seed);

	for (int i = 0; i < width * height; i++)
		zip.putInt(tiles[i].explored);
}


void Map::render() const
{
	static constexpr TCOD_ColorRGB DARK_WALL{0, 0, 100};
	static constexpr TCOD_ColorRGB DARK_GROUND{50, 50, 150};
	static constexpr TCOD_ColorRGB LIGHT_WALL = DARK_GREY;
	static constexpr TCOD_ColorRGB LIGHT_GROUND = LIGHT_BLACK;

	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			auto &[ch, fg, bg] = g_console.at({x, y});
			struct Terrain
			{
				TCOD_ColorRGB visible;
				TCOD_ColorRGB explored;
				int ch;
			} terrain{};

			if (isWall(x,y))
			{
				terrain.visible = LIGHT_GROUND;
				terrain.explored = DARK_WALL;
				terrain.ch = '#';
			}
			else
			{
				terrain.visible = LIGHT_GROUND;
				terrain.explored = DARK_GROUND;
				terrain.ch = '.';
			}

			if (isInFov(x, y))
			{
				ch = terrain.ch;
				fg = WHITE;
				bg = terrain.visible;
			}

			else if (isExplored(x, y))
			{
				// tile.ch = terrain.ch;
				// tile.fg = WHITE;
				bg = terrain.explored;
			}
		}
	}
}


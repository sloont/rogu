#include <SDL3/SDL_events.h>
#include <SDL3/SDL_timer.h>

#include "main.hpp"

static constexpr int WIDTH = 80;
static constexpr int HEIGHT = 43;

Engine::Engine(const int screen_width, const int screen_height)
	: game_status(STARTUP),
	  player(nullptr),
	  map(nullptr),
	  fovRadius(10),
	  screen_width(screen_width),
	  screen_height(screen_height)
{
	running = true;
	gui = new Gui();
}

Engine::~Engine()
{
	for (const auto *actor: actors)
		delete actor;

	delete map;
	delete gui;
}

void Engine::sendToBack(Actor *actor)
{
	// todo
	// left condition here for future error handling.
	// something can definitely go wrong here
	if (
  		const auto owner = std::find(actors.begin(), actors.end(), actor);
		owner != actors.end()
	)
	{
  		actors.erase(owner);
		actors.insert(actors.begin(), actor);
	}
}

Actor *Engine::getClosestMonster(const int x, const int y, const float range) const
{
	Actor *closest = nullptr;
	float best_distance = 1E6f;

	for (const auto actor: actors) {
		if (
			actor != player &&
			actor->destructible &&
			!actor->destructible->isDead()
		) {
			if (
				const float distance = actor->getDistance(x, y);
				distance < best_distance &&
				(distance <= range || range == 0.0f)
			) {
				best_distance = distance;
				closest=actor;
			}
		}
	}

	return closest;
}

Actor *Engine::getActor(const int x, const int y) const
{
	for (const auto actor: actors)
		if (
			actor->x == x
			&& actor->y == y
			&& actor->destructible
			&& !actor->destructible->isDead()
		)
			return actor;

	return nullptr;
}

// todo
// give pickables public render methods?
bool Engine::pickATile(int *x, int *y, const float max_range) const {
	bool picking_tile = true;
	// ensure we are displaying cursor always when in this new, paused loop
	gui->mouseActive = true;

	SDL_Event event;
	while (picking_tile) {
		// do not call engine->render() as this calls context.present()
		// there will be flickering
		while (SDL_PollEvent(&event)) {
			g_console.clear();
			gui->render();
			map->render();
			player->render();
			for (const auto actor: actors)
				if (
					actor != player
					&& map->isInFov(actor->x, actor->y)
				)
					actor->render();

			// todo
			// modify this implementation. kinda works for now but its more of a debug tool
			// if we have cursor shapes with alpha, do we need this?

			// highlight the possible range
			for (int cx = 0; cx < map->width; cx++) {
				for (int cy = 0; cy < map->height; cy++)
				{
					static const auto lighten = [&](const TCOD_ColorRGBA color) {
						// =() writes alpha channel 255
						return TCOD_ColorRGB{
							// todo
							// would like some helpers to do conversions like these
							static_cast<uint8_t>(std::min(roundf(static_cast<float>(color.r) * 1.2f), 255.0f)),
							static_cast<uint8_t>(std::min(roundf(static_cast<float>(color.g) * 1.2f), 255.0f)),
							static_cast<uint8_t>(std::min(roundf(static_cast<float>(color.b) * 1.2f), 255.0f)),
						};
					};

					if (
						map->isInFov(cx, cy)
						&& (
							max_range == 0
							|| player->getDistance(cx, cy) <= max_range
						)
					) {
						g_console.at(cx, cy).bg = lighten(g_console.at(cx, cy).bg);
					}
				}
			}

			switch (event.type) {
				case SDL_EVENT_QUIT: {
					return false;
				}

				case SDL_EVENT_MOUSE_MOTION: {
					setMouseCellCoords(event.motion.x, event.motion.y);
				}
				break;

				case SDL_EVENT_MOUSE_BUTTON_DOWN: {
					// if LMB return good
					if (event.button.button == SDL_BUTTON_LEFT) {
						picking_tile = false;

						if (map->isInFov(mouse.c_x, mouse.c_y)) {
							*x = mouse.c_x;
							*y = mouse.c_y;
							return true;
						}

						gui->message(
							TURQUOISE,
							"Target out of range!"
						);
					}

					// if RMB return bad
					if (event.button.button == SDL_BUTTON_RIGHT) {
						picking_tile = false;
					}

					gui->message(
						TURQUOISE,
						"You cancel reading the scroll"
					);
				}
				break;

				case SDL_EVENT_KEY_DOWN: {
					// strictly internal
					engine.last_key = event.key.key;
				}
				break;
				default:break;
			}

			// todo
			// reconsider this tech when cursor is independent and we can pipe it a preview from pickable
			// const float x_range = static_cast<float>(mouse.c_x) - max_range / 2;
			// const float y_range = static_cast<float>(mouse.c_y) - max_range / 2;
			//
			// for (int x_around = mouse.c_x - static_cast<int>(x_range); x_around <= mouse.c_x + static_cast<int>(x_range); x_around++) {
			// 	for (int y_around = mouse.c_y - (static_cast<int>(y_range)); y_around <= mouse.c_y + static_cast<int>(y_range); y_around++) {
			// 		if (x_around == mouse.c_x && y_around == mouse.c_y) {}
			// 		else if (
			// 			// todo
			// 			// add util distance function
			// 			sqrt(
			// 				(x_around - mouse.c_x) * (x_around - mouse.c_x)
			// 				+ (y_around - mouse.c_y) * (y_around - mouse.c_y)
			// 			) <= max_range
			// 		)
			// 			tcod::draw_rect(
			// 				g_console,
			// 				{x_around, y_around, 1, 1},
			// 				0,
			// 				std::nullopt,
			// 				ORANGE,
			// 				TCOD_BKGND_ADDALPHA(0.2)
			// 			);
			// 	}
			// }
			gui->renderMouseCellCursor();

			g_context.present(g_console);
		}
	}

	return false;
}

void Engine::init()
{
	player = new Actor(40, 25, '@', "player", WHITE);
	player->destructible = new PlayerDestructible(30, 2, "your cadaver");
	player->attacker = new Attacker(5);
	player->ai = new PlayerAi();
	player->container = new Container(26);
	actors.push_back(player);

	map = new Map(WIDTH, HEIGHT);
	map->init(true);

	gui->message(RED, "Welcome stranger!\n Prepare to perish in the Tombs of the Ancient Kings.");
}

void Engine::load()
{
	if (TCODSystem::fileExists("../data/game.sav"))
	{
		TCODZip zip;
		zip.loadFromFile("../data/game.sav");

		// load the map
		const int width = zip.getInt();
		const int height = zip.getInt();

		map = new Map(width, height);

		auto actor = new Actor(0, 0, 0, nullptr, WHITE);
		// then the player
		actors.push_back(actor);
		actor->load(zip);

		// then all the other actors
		int n_actors = zip.getInt();

		while (n_actors > 0)
		{
			actor = new Actor(0, 0, 0, nullptr, WHITE);
			actors.push_back(actor);
			actor->load(zip);
			n_actors--;
		}

		// finally the message log
		gui->load(zip);
	}
	else
	{
		engine.init();
	}
}


void Engine::save()
{
	if (player->destructible->isDead())
		// todo
		// find a system to replace this deprecated function
		TCODSystem::deleteFile("../data/game.sav");

	else
	{
		TCODZip zip;

		// save the map first
		zip.putInt(map->width);
		zip.putInt(map->height);

		map->save(zip);

		// then the player
		player->save(zip);

		// then all the other actors
		for (const auto actor: actors)
			if (actor != player)
				actor->save(zip);

		// finally the message log
		gui->save(zip);
		zip.saveToFile("../data/game.sav");
	}
}

void Engine::update()
{
	SDL_HideCursor();

	if (game_status == STARTUP)
		map->computeFov();

	game_status = IDLE;

	SDL_Event event;

	while (SDL_PollEvent(&event)) {

		switch (event.type) {

			case SDL_EVENT_QUIT:
				running = false;

			break;

			case SDL_EVENT_WINDOW_MOUSE_LEAVE:
				gui->mouseActive = false;

			break;

			case SDL_EVENT_WINDOW_MOUSE_ENTER:
				gui->mouseActive = true;

			break;

			case SDL_EVENT_MOUSE_MOTION:
				gui->mouseActive = true;
				setMouseCellCoords(event.motion.x, event.motion.y);

			break;

			case SDL_EVENT_KEY_DOWN:
				gui->mouseActive = false;
				last_key = event.key.key;
				player->update();

			// not always false despite certain editors' concerns
			if (game_status == NEW_TURN)
				for (const auto actor: actors) {
					if (actor != player)
						actor->update();
			}

			break;

			default:
			break;
		}
	}
}

void Engine::render() const {
	g_console.clear();
	// draw the map first so any changes are drawn on top
	map->render();

	// for (Actor **iterator=actors.begin(); iterator != actors.end(); iterator++)
	//   (*iterator)->render();


	// draw the actors
	for (const auto actor: actors) {
		if (
			actor != player
			&& map->isInFov(actor->x, actor->y)
		)
			actor->render();
	}

	player->render();

	// show the player's stats
	gui->render();
}

void Engine::setMouseCellCoords(const double x, const double y) {
	const auto event_xy = g_context.pixel_to_tile_coordinates(
	std::array<double, 2>{x, y}
);
	engine.mouse = {
		static_cast<int>(event_xy[0]),
		static_cast<int>(event_xy[1])
	};
}







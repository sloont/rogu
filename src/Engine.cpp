#include <SDL3/SDL_events.h>
#include "main.hpp"

static constexpr int WIDTH = 80;
static constexpr int HEIGHT = 43;

Engine::Engine(const int screen_width, const int screen_height)
	: game_status(STARTUP),
	  fovRadius(10),
	  screen_width(screen_width),
	  screen_height(screen_height)
{
	running = true;

	player = new Actor(40, 25, '@', "player", TCOD_ColorRGB{255, 255, 255});
	player->destructible = new PlayerDestructible(30, 2, "your cadaver");
	player->attacker = new Attacker(5);
	player->ai = new PlayerAi();
	player->container = new Container(26);

	actors.emplace_back(player);

	map = new Map(WIDTH, HEIGHT);
	gui = new Gui();

	gui->message(RED, "Welcome stranger!\n Prepare to perish in the Tombs of the Ancient Kings.");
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
  		actors.erase(owner);
		actors.insert(actors.begin(), actor);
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

bool Engine::pickATile(int *x, int *y, float max_range)
{
	bool picking_tile = true;
	SDL_Event event;
	while (picking_tile) {
		// highlight the possible range
		for (int cx = 0; cx < map->width; cx++)
			for (int cy = 0; cy < map->height; cy++) {
				static const auto lighten = [](const TCOD_ColorRGBA color) {
					return TCOD_ColorRGBA{
						static_cast<unsigned char>(round(color.r * 1.2f)),
						static_cast<unsigned char>(round(color.g * 1.2f)),
						static_cast<unsigned char>(round(color.b * 1.2f))
					};
				};

				if (
					map->isInFov(cx, cy) &&
					(max_range == 0 || player->getDistance(cx, cy) <= max_range)
				) {
					const auto bg_color = g_console.at(cx, cy).bg;

					g_console.at(cx, cy).bg = lighten(bg_color);
				}
			}
		render();

		// todo
		// not sure if we need full render calls here or if we can just flush/present
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
				case SDL_EVENT_QUIT: {
					return false;
				}

				case SDL_EVENT_MOUSE_MOTION: {
					setMouseCellCoords(event.motion.x, event.motion.y);
					// tcod::draw_rect(
					// 	g_console,
					// 	{mouse.c_x, mouse.c_y, 1, 1},
					// 	0,
					// 	std::nullopt,
					// 	WHITE,
					// 	TCOD_BKGND_ADDALPHA(0.8)
					// );
					// todo
					// should write this result for error handling
					SDL_FlushRenderer(g_context.get_sdl_renderer());
					g_context.present(g_console);
				}
				break;

				case SDL_EVENT_MOUSE_BUTTON_DOWN: {
					// if LMB return good
					if (event.button.button == SDL_BUTTON_LEFT) {
						picking_tile = false;
						engine.gui->message(LIGHT_YELLOW, "LEFT CLICK");
						*x =  mouse.c_x;
						*y = mouse.c_y;
						return true;
					}

					// if RMB return bad
					if (event.button.button == SDL_BUTTON_RIGHT) {
						picking_tile = false;
						engine.gui->message(LIGHT_YELLOW, "RIGHT CLICK");
					}
				}
				break;

				case SDL_EVENT_KEY_DOWN: {

					picking_tile = false;
					engine.last_key = event.key.key;
					// if key return bad (for now);
					engine.gui->message(LIGHT_YELLOW, "%c", engine.last_key);
				}
				break;
				default:break;
			}
		}
	}
	// todo
	// should write this result for error handling
	SDL_FlushRenderer(g_context.get_sdl_renderer());
	g_context.present(g_console);

	return true;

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
				setMouseCellCoords(event.motion.x, event.motion.y);

			break;

			case SDL_EVENT_KEY_DOWN:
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
	// draw the map
	map->render();

	// for (Actor **iterator=actors.begin(); iterator != actors.end(); iterator++)
	//   (*iterator)->render();

	player->render();
	// show the player's stats
	gui->render();

	// draw the actors
	for (const auto actor: actors) {
		if (map->isInFov(actor->x, actor->y))
			actor->render();
	}

	g_context.present(g_console);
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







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
				auto event_xy = g_context.pixel_to_tile_coordinates(
					std::array<double, 2>{event.motion.x, event.motion.y}
				);
				mouse = {
					static_cast<int>(event_xy[0]),
					static_cast<int>(event_xy[1])
				};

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

	// have to include this lovely piece from the guide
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







#include <SDL3/SDL_events.h>
#include "main.hpp"

extern tcod::Console g_console;
extern tcod::Context g_context;

static constexpr int WIDTH = 80;
static constexpr int HEIGHT = 40;

static constexpr auto WHITE = tcod::ColorRGB{255, 255, 255};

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

  actors.emplace_back(player);

  map = new Map(WIDTH, HEIGHT);
}

Engine::~Engine()
{
  for (const auto *actor: actors)
    delete actor;
  delete map;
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
  if (game_status == STARTUP)
    map->computeFov();

  game_status = IDLE;

  SDL_Event event;

  while (SDL_PollEvent(&event)) {

    switch (event.type) {

      case SDL_EVENT_QUIT:
        running = false;

        break;

      case SDL_EVENT_KEY_DOWN:
        last_key = event.key.key;
        player->update();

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

  // todo
  // have another look at this after gui
  // make sure everything is safe
  char hp_print[64];
  sprintf_s(hp_print, "hp : %d/%d", static_cast<int>(player->destructible->hp), static_cast<int>(player->destructible->max_hp));
  tcod::print(g_console, {0, 0}, hp_print, WHITE, std::nullopt);

  // have to include this lovely piece from the guide
  // for (Actor **iterator=actors.begin(); iterator != actors.end(); iterator++)
  //   (*iterator)->render();

  player->render();

  // draw the actors
  for (const auto actor: actors) {
    if (map->isInFov(actor->x, actor->y))
      actor->render();
  }

  g_context.present(g_console);
}







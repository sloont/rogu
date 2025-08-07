#include "Engine.hpp"

#include <SDL3/SDL_events.h>

#include "Actor.hpp"
#include "Map.hpp"
#include "libtcod.hpp"

extern tcod::Console g_console;
extern tcod::Context g_context;

static constexpr int WIDTH = 80;
static constexpr int HEIGHT = 40;

static constexpr auto WHITE = tcod::ColorRGB{255, 255, 255};

Engine::Engine()
  : game_status(STARTUP),
  fovRadius(10)
{
  running = true;
  player = new Actor(40, 25, '@', "Player", TCOD_ColorRGB{255, 255, 255});
  actors.emplace_back(player);

  map = new Map(WIDTH, HEIGHT);
}

Engine::~Engine()
{
  for (const auto *actor: actors)
    delete actor;
  delete map;
}

void Engine::update()
{
  if (game_status == STARTUP)
    map->computeFov();

  game_status = IDLE;

  // deprecated
  // TCODSystem::checkForEvent(TCOD_EVENT_KEY_PRESS, &key, nullptr);

  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    int dx = 0;
    int dy = 0;
    switch (event.type) {

      case SDL_EVENT_QUIT:
        running = false;

        break;

      case SDL_EVENT_KEY_DOWN:
        switch (event.key.key) {
          case SDLK_UP:
            dy = -1;
            break;

          case SDLK_DOWN:

            dy = 1;
            break;

          case SDLK_LEFT:
            dx = -1;
            break;

          case SDLK_RIGHT:
            dx = 1;
            break;

          default:
            break;
        }

        if (dx != 0 || dy != 0) {
          game_status = NEW_TURN;
          if (player->moveOrAttack(player->x + dx, player->y + dy))
            map->computeFov();
        }

        if (game_status == NEW_TURN)
          for (auto iterator = actors.begin(); iterator != actors.end(); ++iterator) {
            if (Actor *actor = *iterator; actor != player)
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

  tcod::print(g_console, {0, 0}, "Hello World", WHITE, std::nullopt);

  // have to include this lovely piece from the guide
  // for (Actor **iterator=actors.begin(); iterator != actors.end(); iterator++)
  //   (*iterator)->render();

  // draw the actors
  for (const auto actor: actors) {
    if (map->isInFov(actor->x, actor->y))
      actor->render();
  }

  g_context.present(g_console);
}







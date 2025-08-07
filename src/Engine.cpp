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
  : computeFov(true),
  fovRadius(10)
{
  running = true;
  player = new Actor(40, 25, '@', TCOD_ColorRGB{255, 255, 255});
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
  // todo
  // need to duplicate this check for now because we stray from the
  // original guide's engine loop structure. if not here, map is dark
  // until some kind of SDL_Event is processed
  if (computeFov) {
    map->computeFov();
    computeFov = false;
  }
  // deprecated
  // TCODSystem::checkForEvent(TCOD_EVENT_KEY_PRESS, &key, nullptr);

  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    switch (event.type) {

      case SDL_EVENT_QUIT:
        running = false;
        break;

      case SDL_EVENT_KEY_DOWN:
        switch (event.key.key) {
          case SDLK_UP:
            if (!map->isWall(player->x, player->y - 1)) {
              player->y--;
              computeFov = true;
            }
            break;
          case SDLK_DOWN:
            if (!map->isWall(player->x, player->y + 1)) {
              player->y++;
              computeFov = true;
            }
            break;
          case SDLK_LEFT:
            if (!map->isWall(player->x - 1, player->y)) {
              player->x--;
              computeFov = true;
            }
            break;
          case SDLK_RIGHT:
            if (!map->isWall(player->x + 1, player->y)) {
              player->x++;
              computeFov = true;
            }
            break;

          default:
            break;
        }

        if (computeFov) {
          map->computeFov();
          computeFov = false;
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







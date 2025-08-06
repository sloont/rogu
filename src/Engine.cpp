#include "Engine.hpp"

#include <SDL3/SDL_events.h>

#include "Actor.hpp"
#include "Map.hpp"
#include "libtcod.hpp"

extern tcod::Console g_console;
extern tcod::Context g_context;

constexpr int WIDTH = 80;
constexpr int HEIGHT = 40;

Engine::Engine()
{
  running = true;
  player = new Actor(40, 25, '@', TCOD_ColorRGB{255, 255, 255});
  actors.emplace_back(player);
  npc = new Actor(60, 13, '@', TCOD_ColorRGB{100, 200, 200});
  actors.emplace_back(npc);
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
            if (!map->isWall(player->x, player->y - 1))
              player->y-= 1;
            break;
          case SDLK_DOWN:
            if (!map->isWall(player->x, player->y + 1))
              player->y++;
            break;
          case SDLK_LEFT:
            if (!map->isWall(player->x - 1, player->y))
              player->x--;
            break;
          case SDLK_RIGHT:
            if (!map->isWall(player->x + 1, player->y))
              player->x++;
            break;

          default:
            break;
        }

        break;

      default:
        break;
    }
  }
}

static constexpr auto WHITE = tcod::ColorRGB{255, 255, 255};

void Engine::render()
{
  g_console.clear();
  // draw the map
  map->render();

  tcod::print(g_console, {0, 0}, "Hello World", WHITE, std::nullopt);
  //   if (g_console.in_bounds(g_player)) {
  //     g_console.at(g_player).ch = '@';
  //   }

  // have to include this lovely piece from the guide
  // for (Actor **iterator=actors.begin(); iterator != actors.end(); iterator++)
  //   (*iterator)->render();

  // draw the actors
  for (const auto actor: actors) {

    actor->render();
  }

  g_context.present(g_console);
}







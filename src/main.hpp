#ifndef MAIN_HPP
#define MAIN_HPP

#include "libtcod.hpp"
#include <SDL3/SDL_render.h>
// resolve a circular dependency with Actor and components
class Actor;
#include "Destructible.hpp"
#include "Attacker.hpp"
#include "Ai.hpp"
#include "Pickable.hpp"
#include "Container.hpp"
#include "Actor.hpp"
#include "Map.hpp"
#include "Gui.hpp"
#include "Engine.hpp"

extern tcod::Console g_console;
extern tcod::Context g_context;

// todo
// move a predefined color pallet into this file
static constexpr auto LIGHT_GREY = TCOD_ColorRGB{159, 159, 159};
static constexpr auto RED = TCOD_ColorRGB{255, 0, 0};
static constexpr auto WHITE = TCOD_ColorRGB{255, 255, 255};
static constexpr auto BLACK = TCOD_ColorRGB{0, 0, 0};
static constexpr auto LIGHT_RED = TCOD_ColorRGB{255, 63, 63};
static constexpr auto DARKER_RED = TCOD_ColorRGB{127, 0, 0};
static constexpr auto CYAN = TCOD_ColorRGB{0, 255, 255};
static constexpr auto ORANGE = TCOD_ColorRGB{255, 127, 127};
static constexpr auto LIGHT_BLUE = TCOD_ColorRGB{63, 63, 255};
static constexpr auto YELLOW = TCOD_ColorRGB{255, 255, 0};
static constexpr auto DESATURATED_GREEN = TCOD_ColorRGB{63, 127, 63};
static constexpr auto DARKER_GREEN = TCOD_ColorRGB{0, 127, 0};
static constexpr auto VIOLET = TCOD_ColorRGB{127, 0, 255};
static constexpr auto LIGHT_YELLOW = TCOD_ColorRGB{63, 255, 255};

#endif //MAIN_HPP

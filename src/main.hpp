#ifndef MAIN_HPP
#define MAIN_HPP

#include "libtcod.hpp"
#include <SDL3/SDL_render.h>
#include <cmath>
// resolve a circular dependency with Actor and components
class Actor;
#include "Persistent.hpp"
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
extern TCOD_ViewportOptions vp_options;

// todo
// move a predefined color pallet into this file
static constexpr auto WHITE				= TCOD_ColorRGB{245, 243, 251};
static constexpr auto DARK_GREY			= TCOD_ColorRGB{101,  94, 110};
static constexpr auto RED				= TCOD_ColorRGB{255,   0,   0};
static constexpr auto LIGHT_GREY		= TCOD_ColorRGB{158, 162, 179};
static constexpr auto LIGHT_BLACK		= TCOD_ColorRGB{ 36,  37,  42};
static constexpr auto BLACK				= TCOD_ColorRGB{  6,   7,  13};
static constexpr auto LIGHT_RED			= TCOD_ColorRGB{255,  63,  63};
static constexpr auto DARK_RED          = TCOD_ColorRGB{191,   0,   0};
static constexpr auto DARKER_RED		= TCOD_ColorRGB{127,   0,   0};
static constexpr auto TURQUOISE			= TCOD_ColorRGB{ 92, 224, 237};
static constexpr auto CYAN				= TCOD_ColorRGB{  0, 136, 169};
static constexpr auto ORANGE			= TCOD_ColorRGB{255,  83,   1};
static constexpr auto LIGHT_BLUE		= TCOD_ColorRGB{ 63,  63, 255};
static constexpr auto YELLOW			= TCOD_ColorRGB{255, 255,   0};
static constexpr auto DESATURATED_GREEN	= TCOD_ColorRGB{ 63, 127,  63};
static constexpr auto DARKER_GREEN		= TCOD_ColorRGB{  0, 127,   0};
static constexpr auto VIOLET			= TCOD_ColorRGB{127,   0, 255};
static constexpr auto LIGHT_YELLOW		= TCOD_ColorRGB{255, 255, 127};

#endif //MAIN_HPP

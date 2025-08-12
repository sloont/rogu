#ifndef MAIN_HPP
#define MAIN_HPP

#include "libtcod.hpp"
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
// move a predefined color pallete into this file
static constexpr auto LIGHT_GREY = TCOD_ColorRGB{159, 159, 159};
static constexpr auto RED = TCOD_ColorRGB{255, 0, 0};

#endif //MAIN_HPP

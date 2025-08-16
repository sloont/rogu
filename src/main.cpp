// #define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <filesystem>
#include "main.hpp"

/// Return the data directory.
auto get_data_dir() -> std::filesystem::path {
	static auto root_directory = std::filesystem::path{"."};  // Begin at the working directory.
	while (!std::filesystem::exists(root_directory / "data")) {
		// If the current working directory is missing the data dir then it will assume it exists in any parent directory.
		root_directory /= "..";
		if (!std::filesystem::exists(root_directory)) {
			throw std::runtime_error("Could not find the data directory.");
		}
	}
	return root_directory / "data";
};

tcod::Console g_console;  // The global console object.
tcod::Context g_context;  // The global libtcod context.
TCOD_ViewportOptions vp_options; // Stores clear color

Engine engine{80, 50};

int main(int argc, char **argv)
{
	auto params = TCOD_ContextParams{};
	params.argc = argc;
	params.argv = argv;
	params.renderer_type = TCOD_RENDERER_SDL2;
	params.vsync = 1;
	params.sdl_window_flags = SDL_WINDOW_RESIZABLE;
	params.window_title = "rogue";

	auto tileset = tcod::load_tilesheet(get_data_dir() / "dejavu16x16_gs_tc.png", {32, 8}, tcod::CHARMAP_TCOD);
	params.tileset = tileset.get();

	g_console = tcod::Console{80, 50};
	params.console = g_console.get();
	vp_options = TCOD_ViewportOptions{};
	vp_options.clear_color = BLACK;
	g_context = tcod::Context(params);

	engine.load();

	while (engine.running)
	{
		engine.update();
		engine.render();

		g_context.present(g_console);
	}

	engine.save();

	return 0;
}

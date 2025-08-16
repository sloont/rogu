#include "main.hpp"

static constexpr int PANEL_HEIGHT = 7;
static constexpr int BAR_WIDTH = 20;

Gui::Gui()
{
	console = new tcod::Console{engine.screen_width, PANEL_HEIGHT};
}

Gui::~Gui()
{
	delete console;
	for (const auto msg: log)
		delete msg;
}

void Gui::load(TCODZip &zip)
{
	int n_messages = zip.getInt();

	while (n_messages > 0)
	{
		const char *text = zip.getString();
		const TCODColor c = zip.getColor();
		const auto color = TCOD_ColorRGB{c.r, c.g, c.b};
		message(color, text);
		n_messages--;
	}
}

void Gui::save(TCODZip &zip)
{
	zip.putInt(static_cast<int>(log.size()));

	for (const auto message: log)
	{
		const auto color = TCODColor{message->color.r, message->color.g, message->color.b};
		zip.putString(message->text);
		zip.putColor(&color);
	}
}

static constexpr auto MSG_X = BAR_WIDTH + 2;
static constexpr auto MSG_HEIGHT = PANEL_HEIGHT - 1;


void Gui::render() const {
	// clear the GUI console
	tcod::draw_rect(
		*console,
		{0, console->get_height() - PANEL_HEIGHT, console->get_width(), PANEL_HEIGHT},
		'-',
		BLACK,
		BLACK
	);

	// draw the health bar
	renderBar(
		1, 1,
		BAR_WIDTH, "hp",
		engine.player->destructible->hp,
		engine.player->destructible->max_hp,
		LIGHT_RED,
		DARKER_RED
	);

	// draw the message log
	int y = 1;
	float color_coef = 0.4f;

	for (const auto msg: log) {
		static const auto darken = [color_coef](const TCOD_ColorRGB color) {
			return TCOD_ColorRGB{
				static_cast<uint8_t>(std::round(static_cast<float>(color.r) * color_coef)),
				static_cast<uint8_t>(round(static_cast<float>(color.g) * color_coef)),
				static_cast<uint8_t>(round(static_cast<float>(color.b) * color_coef))
			};
		};

		// todo
		// why does print_rect not write the background color here?
		//
		// maybe related in console.c:~196 in TCOD_console_blit_cell_
		// "Source is space, so keep current glyph"
		tcod::print_rect(
			*console,
			{MSG_X, y},
			msg->text,
			darken(msg->color),
			std::nullopt
		);

		y++;

		if (color_coef < 1.0f)
			color_coef += 0.3f;
	}

	// render mouse look before blit
	renderMouseLook();
	// todo
	//cursor needs to be its own class
	renderMouseCellCursor();
	renderColorPaletteDebug();

	// blit the GUI console on the root console
	tcod::blit(
		g_console,
		*console,
		{0, engine.screen_height - PANEL_HEIGHT},
		{
			0,
			0,
			engine.screen_width,
			PANEL_HEIGHT,
		}
	);
}

void Gui::renderBar(
	const int x, const int y, const int width,
	const char *name,
	const float value, const float max_value,
	const TCOD_ColorRGB &bar_color,
	const TCOD_ColorRGB &back_color
) const {
	// fill the background
	tcod::draw_rect(
		*console,
		{x, y, width, 1},
		'-',
		back_color, back_color,
		TCOD_BKGND_SET
	);

	if (
		const auto bar_width = static_cast<int>(value / max_value * static_cast<float>(width));
		bar_width > 0
	) {
		// draw the bar
		tcod::draw_rect(
			*console,
			{x, y, bar_width, 1},
			'-',
			bar_color, bar_color,
			TCOD_BKGND_SET
		);
	}

	// print text on top of the bar
	char bar_print[64];

	// sprintf_s(bar_print, "%s : %g/%g", name, value, max_value);
	sprintf_s(bar_print, "%s: %g/%g", name, value, max_value);

	tcod::print(
		*console,
		{x, y},
		bar_print,
		WHITE,
		std::nullopt
		// using this flag breaks
		// TCOD_CENTER
	);
}

void Gui::renderMouseLook() const
{
	if (!engine.map->isInFov(engine.mouse.c_x, engine.mouse.c_y))
		// if mouse is out of fov, nothing to render
		return;

	char buf[128] = ""; // char buf[128] = {'\0'} or // char buf[128]; buf[0] = 0;
	bool first = true;

	for (const auto actor: engine.actors) {
		if (actor->x == engine.mouse.c_x && actor->y == engine.mouse.c_y) {
			if (!first)
				strcat_s(buf, ", ");
			else
				first = false;

			strcat_s(buf, actor->name);
		}


		// display the list of actors under the mouse cursor
		tcod::print(*console, {1, 0}, buf, LIGHT_GREY, std::nullopt);
	}
}

// todo
// crashed here when maximizing window
void Gui::renderMouseCellCursor() const {
	// need the context for calling from engine
	if (this->mouseActive) {
		if (engine.map->isInFov(engine.mouse.c_x, engine.mouse.c_y))
		{
			const auto &[ch, fg, bg] = g_console.at({engine.mouse.c_x, engine.mouse.c_y});

			tcod::draw_rect(
				g_console,
				{engine.mouse.c_x, engine.mouse.c_y, 1, 1},
				ch,
				TCOD_ColorRGB{bg.r, bg.g, bg.b},
				TCOD_ColorRGB{fg.r, fg.g, fg.b},
				TCOD_BKGND_ADDALPHA(0.8)
			);
		}
		else
		{
			tcod::draw_rect(
				g_console,
				{engine.mouse.c_x, engine.mouse.c_y, 1, 1},
				0,
				std::nullopt,
				WHITE,
				TCOD_BKGND_ADDALPHA(0.4)
			);
		}
	}

}

void Gui::renderColorPaletteDebug() const
{
	static constexpr std::array<TCOD_ColorRGB, BAR_WIDTH - 1> COLOR = {
		DARKER_RED,
		RED,
		LIGHT_RED,
		ORANGE,
		YELLOW,
		LIGHT_YELLOW,
		DESATURATED_GREEN,
		DARKER_GREEN,
		TURQUOISE,
		CYAN,
		LIGHT_BLUE,
		VIOLET,
		WHITE,
		LIGHT_GREY,
		DARK_GREY,
		LIGHT_BLACK
	};

	tcod::draw_rect(
		*console,
		{1, 2, BAR_WIDTH - 1, 4},
		' ',
		std::nullopt,
		LIGHT_BLACK
	);

	for (int i = 0; i < COLOR.size(); i++)
	{
		tcod::draw_rect(
			*console,
			{i + 1, 3, 1, 1},
			' ',
			std::nullopt,
			COLOR[i]
		);

		tcod::draw_rect(
			*console,
			{i + 1, 4, 1, 1},
			'?',
			COLOR[i],
			LIGHT_BLACK
		);
	}
}

Gui::Message::Message(const char *text, const TCOD_ColorRGB &color)
	: color(color)
{
	this->text = new char[strlen(text) + 1];
	strcpy_s(this->text, strlen(text) + 1, text);
}

Gui::Message::~Message()
{
	delete [] text;
}

void Gui::message(const TCOD_ColorRGB &color, const char *text, ...)
{
	// build the text
	va_list ap;
	char buf[128];
	va_start(ap, text);
	vsprintf_s(buf, text, ap);
	va_end(ap);

	char *line_begin = buf;
	char *line_end;

	do {
		// make room for the new message
		if (log.size() == MSG_HEIGHT) {
			const Message *to_remove = log.at(0);
			log.erase(log.begin());
			delete to_remove;
		}

		// detect end of the line
		line_end = strchr(line_begin, '\n');

		if (line_end)
			*line_end = '\0';

		// add a new message to the log
		auto msg = new Message(line_begin, color);
		log.push_back(msg);

		// go to next line
		if (line_end)
			line_begin = line_end + 1;

	} while (line_end);
}

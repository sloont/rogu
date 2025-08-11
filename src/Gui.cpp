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

static constexpr auto BLACK = TCOD_ColorRGB{0, 0, 0};
static constexpr auto WHITE = TCOD_ColorRGB{255, 255, 255};

static constexpr auto LIGHT_RED = TCOD_ColorRGB{255, 63, 63};
static constexpr auto DARKER_RED = TCOD_ColorRGB{127, 0, 0};
// used for testing
static constexpr auto CYAN = TCOD_ColorRGB{0, 255, 255};

static constexpr auto MSG_X = BAR_WIDTH + 2;
static constexpr auto MSG_HEIGHT = PANEL_HEIGHT - 1;


void Gui::render() const {
	// clear the GUI console
	tcod::draw_rect(
		*console,
		{0, 0, console->get_width(), console->get_height()},
		0,
		std::nullopt, BLACK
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
		const auto darken = [color_coef](const TCOD_ColorRGB color) {
			return TCOD_ColorRGB{
				static_cast<unsigned char>(round(color.r * color_coef)),
				static_cast<unsigned char>(round(color.g * color_coef)),
				static_cast<unsigned char>(round(color.b * color_coef))
			};
		};

		// todo
		// this also doesn't work. (see comment above print)
		tcod::draw_rect(
			*console,
			{MSG_X, y, console->get_width() - MSG_X, 1},
			'-',
			std::nullopt,
			CYAN
		);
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
			BLACK
		);

		y++;

		if (color_coef < 1.0f)
			color_coef += 0.3f;
	}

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
		0,
		std::nullopt, back_color,
		TCOD_BKGND_SET
	);

	if (
		const auto bar_width = static_cast<int>(value / max_value * width);
		bar_width > 0
	) {
		// draw the bar
		tcod::draw_rect(
			*console,
			{x, y, bar_width, 1},
			0,
			std::nullopt, bar_color,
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
		log.emplace_back(msg);

		// go to next line
		if (line_end)
			line_begin = line_end + 1;

	} while (line_end);
}

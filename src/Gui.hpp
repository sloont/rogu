#ifndef GUI_HPP
#define GUI_HPP
#include "libtcod.hpp"

class Gui final : public Persistent
{
public:
	bool mouseActive = false;

	Gui();
	~Gui() override;

	void message(const TCOD_ColorRGB &color, const char *text, ...);
	void renderMouseCellCursor() const;

	void load(TCODZip &zip) override;
	void save(TCODZip &zip) override;
	void render() const;

protected:
	tcod::Console *console;

	struct Message {
		char *text;
		TCOD_ColorRGB color;
		Message(const char *text, const TCOD_ColorRGB &color);
		~Message();
	};
	std::vector<Message *> log;

	void renderBar(
		int x, int y, int width,
		const char *name,
		float value, float max_value,
		const TCOD_ColorRGB &bar_color, const TCOD_ColorRGB &back_color
	) const;

	void renderMouseLook() const;
	void renderColorPaletteDebug() const;

};

#endif //GUI_HPP

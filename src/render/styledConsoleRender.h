#ifndef STYLED_CONSOLE_RENDER_H
#define STYLED_CONSOLE_RENDER_H

#include "consoleRender.h"

template <typename Palette = RenderPalette>
class StyledConsoleRender : public ConsoleRender {
	public:
		explicit StyledConsoleRender(const Palette& palette = Palette{}):
			ConsoleRender(palette) {
		}
};

#endif

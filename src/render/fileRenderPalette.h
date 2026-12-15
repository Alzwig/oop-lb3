#ifndef FILE_RENDER_PALETTE_H
#define FILE_RENDER_PALETTE_H

#include "renderPalette.h"
#include "../third_party/nlohmann/json.hpp"

class FileRenderPalette : public RenderPalette {
	public:
		explicit FileRenderPalette(const std::string& path);

	private:
		void ReadMode(const nlohmann::json& section, RenderMode mode);
		std::string ReadColor(const std::string& name, bool background) const;
};

#endif

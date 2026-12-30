#include <string>
#pragma once
#ifndef ES_CORE_COMPONENTS_COLOR_PALETTE_COMPONENT_H
#define ES_CORE_COMPONENTS_COLOR_PALETTE_COMPONENT_H

#include "GuiComponent.h"

// Reference strip for display menus: a black to white row above a row of colors.
class ColorPaletteComponent : public GuiComponent
{
public:
	ColorPaletteComponent(Window* window);

	void render(const Transform4x4f& parentTrans) override;
};

#endif // ES_CORE_COMPONENTS_COLOR_PALETTE_COMPONENT_H

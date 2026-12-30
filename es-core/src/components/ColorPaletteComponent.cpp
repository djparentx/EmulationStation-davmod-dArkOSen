#include <string>
#include "components/ColorPaletteComponent.h"

#include "renderers/Renderer.h"
#include <vector>

// finer steps at both ends, where black level and contrast crush detail first
static const std::vector<unsigned int> GRAYS = {
	0x000000FF, 0x080808FF, 0x101010FF, 0x181818FF, 0x202020FF, 0x404040FF, 0x606060FF,
	0x808080FF, 0xA0A0A0FF, 0xC0C0C0FF, 0xE0E0E0FF, 0xF0F0F0FF, 0xF8F8F8FF, 0xFFFFFFFF
};

// red, green, blue, cyan, magenta, yellow at 75% so changes in either direction show, then skin
static const std::vector<unsigned int> COLORS = {
	0xC00000FF, 0x00C000FF, 0x0000C0FF, 0x00C0C0FF, 0xC000C0FF, 0xC0C000FF, 0xD8A080FF
};

static void drawSwatches(const std::vector<unsigned int>& colors, float x, float y, float width, float height)
{
	const float step = width / colors.size();
	for (size_t i = 0; i < colors.size(); i++)
		Renderer::drawRect(x + i * step, y, step, height, colors[i]);
}

ColorPaletteComponent::ColorPaletteComponent(Window* window) : GuiComponent(window)
{
	setSize(0, Renderer::getScreenHeight() * 0.09f); // the menu sets the width
}

void ColorPaletteComponent::render(const Transform4x4f& parentTrans)
{
	Renderer::setMatrix(parentTrans * getTransform());

	const float margin = mSize.x() * 0.03f;
	const float rowHeight = mSize.y() * 0.42f; // leaves a gap below the strip
	drawSwatches(GRAYS, margin, 0, mSize.x() - margin * 2, rowHeight);
	drawSwatches(COLORS, margin, rowHeight, mSize.x() - margin * 2, rowHeight);
}

#include <string>
#pragma once
#ifndef ES_CORE_DISPLAY_PANEL_CONTROL_H
#define ES_CORE_DISPLAY_PANEL_CONTROL_H

#include <memory>
#include <unistd.h>
#include <fcntl.h>

/*!
Singleton pattern. Call getInstance() to get an object.
*/
class DisplayPanelControl
{
	static std::weak_ptr<DisplayPanelControl> sInstance;

	DisplayPanelControl();	

public:
	static std::shared_ptr<DisplayPanelControl> & getInstance();

	void init();

	bool isAvailable();

	int getBrightness();
	int getMaxBrightness() const;
	int getBrightnessLevel();
	void setBrightnessLevel(int brightness_level);

	~DisplayPanelControl();

private:
	bool mExistBrightnessctl;
};

#endif // ES_CORE_DISPLAY_PANEL_CONTROL_H

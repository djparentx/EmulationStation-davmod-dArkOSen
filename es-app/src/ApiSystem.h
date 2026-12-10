#ifndef API_SYSTEM
#define API_SYSTEM

#include <string>
#include <functional>
#include <vector>
#include "platform.h"

class Window;

namespace UpdateState
{
	enum State
	{
		NO_UPDATE,
		UPDATER_RUNNING,
		UPDATE_READY
	};
}

struct ThemeDownloadInfo
{
	bool installed;
	std::string name;
	std::string url;
};

class ApiSystem 
{
public:
	static UpdateState::State state;

	static std::pair<std::string, int> updateSystem(const std::function<void(const std::string)>& func = nullptr);
	static std::string checkUpdateVersion();
	static void startUpdate(Window* c);

	static std::vector<ThemeDownloadInfo> getThemesList();
	static std::pair<std::string, int> installTheme(std::string themeName, const std::function<void(const std::string)>& func = nullptr);

    static ApiSystem* getInstance();
	virtual void deinit() { };

	int	getBrightnessLevel();
	bool	getBrighness(int& value);
	void	setBrighness(int value);
	float	getGamma();
	void	setGamma(float value);
	int	getTone();
	void	setTone(int value);
	int	getEffectiveTone();
	bool	isNightFilterActive();
	bool	getNightFilterEnabled();
	int	getNightFilterStart();
	int	getNightFilterEnd();
	int	getNightFilterTone();
	void	setNightFilter(bool enabled, int start, int end, int tone);
	void	previewNightTone(int tone);
	void	endNightPreview();
	struct VideoSettings { bool enabled; int brightness; float gamma; int tone; };
	VideoSettings getVideoSettings();
	void	setVideoSettings(const VideoSettings& v);
	void	previewVideoSettings(int brightness, float gamma, int tone);
	void	endVideoPreview();
	void	recoverVideoSettings();
    BatteryInformation getBatteryInformation(bool summary = true);

protected:
    static ApiSystem* instance;
};

#endif


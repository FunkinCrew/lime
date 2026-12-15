#pragma once

#include <system/CFFI.h>

namespace lime
{

	class Gamepad
	{
	  public:
		static bool Connect(int id);
		static bool Disconnect(int id);
		static void AddMapping(const char *content);
		static char *GetDeviceGUID(int id);
		static const char *GetDeviceName(int id);
		static int GetDeviceType(int id);
		static int GetButtonLabel(int id, int button);
		static value GetPowerInfo(int id);
		static bool HasRumble(int id);
		static bool Rumble(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration);
		static bool HasRumbleTriggers(int id);
		static bool RumbleTriggers(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration);
		static bool HasRGBLED(int id);
		static bool HasMonoLED(int id);
		static bool SetLED(int id, int red, int green, int blue);
	};

} // namespace lime
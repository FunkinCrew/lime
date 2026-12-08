#pragma once

#include <system/CFFI.h>

namespace lime
{

	class Joystick
	{
	  public:
		static bool Connect(int id);
		static bool Disconnect(int id);
		static char *GetDeviceGUID(int id);
		static const char *GetDeviceName(int id);
		static value GetPowerInfo(int id);
		static int GetNumAxes(int id);
		static int GetNumButtons(int id);
		static int GetNumHats(int id);
		static void Rumble(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration);
		static void RumbleTriggers(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration);
		static void SetLED(int id, int red, int green, int blue);
	};

} // namespace lime
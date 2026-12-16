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
		static bool HasSensor(int id, int type);
		static bool SetSensorEnabled(int id, int type, bool enabled);
		static bool IsSensorEnabled(int id, int type);
		static float GetSensorDataRate(int id, int type);
		static value GetSensorData(int id, int type);
	};

} // namespace lime
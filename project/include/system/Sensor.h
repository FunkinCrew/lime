#pragma once

#include <system/CFFI.h>

namespace lime
{

	class Sensor
	{
	  public:
		static value GetDevices();
		static bool Open(int id);
		static bool Close(int id);
		static const char *GetDeviceName(int id);
		static int GetDeviceType(int id);
	};

} // namespace lime

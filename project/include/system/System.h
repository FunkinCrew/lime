#pragma once

#include <stdio.h>
#include <string>
#include <system/CFFI.h>

namespace lime
{

	enum SystemDirectory
	{
		APPLICATION,
		APPLICATION_STORAGE,
		APPLICATION_EXTERNAL_STORAGE,
		DESKTOP,
		DOCUMENTS,
		USER,
		CACHE
	};

	class System
	{
	  public:
		static value GetDeviceModel();
		static value GetDeviceVendor();
		static int GetDeviceFormFactor();
		static bool IsChromebook();
		static bool IsDeXMode();
		static bool IsGooglePlayOnPC();
		static bool IsUbuntuTouch();
		static value GetPlatformLabel();
		static value GetPlatformName();
		static value GetPlatformVersion();
		static int GetSDKVersion();
		static double GetTimer();
		static int GetTheme();
		static value GetPowerInfo();
		static bool GetAllowScreenTimeout();
		static bool SetAllowScreenTimeout(bool allow);
		static bool ShowToast(value message, int duration, int gravity, int xoffset, int yoffset);
		static bool RequestPermission(value permission, value callback);
		static void OpenFile(value path);
		static void OpenURL(value url, value target);
		static value GetHint(value key);
		static void SetHint(value key, value hintValue);
		static value GetPreferredLocales();
		static value GetDirectory(SystemDirectory type, value company, value title);
		static int GetNumDisplays();
		static bool GetDisplay(int id, value display);
		static value GetSupportedDisplayModes(int id);
#ifdef HX_WINDOWS
		static int GetWindowsConsoleMode(int handleType);
		static bool SetWindowsConsoleMode(int handleType, int mode);
#endif
	};

} // namespace lime

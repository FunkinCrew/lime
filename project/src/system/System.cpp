#include <graphics/PixelFormat.h>
#include <math/Rectangle.h>
#include <system/DisplayMode.h>
#include <system/JNI.h>
#include <system/System.h>

#if defined(IPHONE)
#import <sys/utsname.h>
#import <UIKit/UIKit.h>
#elif defined(HX_WINDOWS)
#define _WIN32_DCOM

#include <comutil.h>
#include <iostream>
#include <wbemidl.h>
#endif

#include <codecvt>
#include <locale>
#include <SDL3/SDL.h>
#include <string>

namespace lime
{

#ifdef ANDROID
	static void SDLCALL requestAndroidPermissionCallback(void *userdata, const char *permission, bool granted)
	{
		int base = 0;

		gc_set_top_of_stack(&base, true);

		AutoGCRoot *root = (AutoGCRoot *)userdata;

		val_call2(root->get(), alloc_string(permission), alloc_bool(granted));

		delete root;

		gc_set_top_of_stack(0, true);
	}
#endif

#ifdef HX_WINDOWS
	value GetWMIValue(BSTR query, BSTR field)
	{
		HRESULT hres = 0;
		IWbemLocator *pLoc = NULL;
		IWbemServices *pSvc = NULL;
		IEnumWbemClassObject *pEnumerator = NULL;
		IWbemClassObject *pclsObj = NULL;
		ULONG uReturn = 0;
		char *result = NULL;

		hres = CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID *)&pLoc);

		if (FAILED(hres))
		{
			return alloc_null();
		}

		hres = pLoc->ConnectServer(_bstr_t(L"ROOT\\CIMV2"), NULL, NULL, 0, NULL, 0, 0, &pSvc);

		if (FAILED(hres))
		{
			pLoc->Release();
			return alloc_null();
		}

		hres = CoSetProxyBlanket(pSvc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE);

		if (FAILED(hres))
		{
			pSvc->Release();
			pLoc->Release();
			return alloc_null();
		}

		hres = pSvc->ExecQuery(bstr_t(L"WQL"), query, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &pEnumerator);

		if (FAILED(hres))
		{
			pSvc->Release();
			pLoc->Release();
			return alloc_null();
		}

		while (pEnumerator)
		{
			HRESULT hr = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);

			if (uReturn == 0)
			{
				break;
			}

			VARIANT vtProp;
			hr = pclsObj->Get(field, 0, &vtProp, 0, 0);
			if (SUCCEEDED(hr) && vtProp.vt == VT_BSTR && vtProp.bstrVal)
			{
				int len = WideCharToMultiByte(CP_UTF8, 0, vtProp.bstrVal, -1, NULL, 0, NULL, NULL);
				free(result);
				result = (char *)malloc(len);
				WideCharToMultiByte(CP_UTF8, 0, vtProp.bstrVal, -1, result, len, NULL, NULL);
			}
			VariantClear(&vtProp);
			pclsObj->Release();
		}

		pSvc->Release();
		pLoc->Release();
		pEnumerator->Release();

		if (!result)
		{
			return alloc_null();
		}

		value out = alloc_string(result);

		free(result);

		return out;
	}
#endif

	value System::GetDeviceModel()
	{
#if defined(IPHONE)
		struct utsname systemInfo;
		uname(&systemInfo);
		return alloc_string(systemInfo.machine);
#elif defined(HX_WINDOWS)
		return GetWMIValue(_bstr_t(L"SELECT * FROM Win32_ComputerSystemProduct"), _bstr_t(L"Version"));
#else
		return alloc_null();
#endif
	}

	value System::GetDeviceVendor()
	{
#ifdef HX_WINDOWS
		return GetWMIValue(_bstr_t(L"SELECT * FROM Win32_ComputerSystemProduct"), _bstr_t(L"Vendor"));
#else
		return alloc_null();
#endif
	}

	int System::GetDeviceFormFactor()
	{
		return (int)SDL_GetDeviceFormFactor();
	}

	bool System::IsChromebook()
	{
#ifdef ANDROID
		return SDL_IsChromebook();
#else
		return false;
#endif
	}

	bool System::IsDeXMode()
	{
#ifdef ANDROID
		return SDL_IsDeXMode();
#else
		return false;
#endif
	}

	bool System::IsGooglePlayOnPC()
	{
#ifdef ANDROID
		return SDL_IsGooglePlayOnPC();
#else
		return false;
#endif
	}

	bool System::IsUbuntuTouch()
	{
#ifdef HX_LINUX
		return SDL_IsUbuntuTouch();
#else
		return false;
#endif
	}

	value System::GetPlatformLabel()
	{
#ifdef HX_WINDOWS
		return GetWMIValue(_bstr_t(L"SELECT * FROM Win32_OperatingSystem"), _bstr_t(L"Caption"));
#else
		return alloc_null();
#endif
	}

	value System::GetPlatformName()
	{
		return alloc_string(SDL_GetPlatform());
	}

	value System::GetPlatformVersion()
	{
#if defined(IPHONE)
		return alloc_string(UIDevice.currentDevice.systemVersion.UTF8String);
#elif defined(HX_WINDOWS)
		return GetWMIValue(_bstr_t(L"SELECT * FROM Win32_OperatingSystem"), _bstr_t(L"Version"));
#else
		return alloc_null();
#endif
	}

	int System::GetSDKVersion()
	{
#ifdef ANDROID
		return SDL_GetAndroidSDKVersion();
#else
		return -1;
#endif
	}

	double System::GetTimer()
	{
		return SDL_GetTicksNS();
	}

	int System::GetTheme()
	{
		return SDL_GetSystemTheme();
	}

	value System::GetPowerInfo()
	{
		int percent = 0;

		SDL_PowerState state = SDL_GetPowerInfo(NULL, &percent);

		value powerInfo = alloc_empty_object();

		alloc_field(powerInfo, val_id("percent"), alloc_int(percent));

		alloc_field(powerInfo, val_id("state"), alloc_int(state));

		return powerInfo;
	}

	bool System::GetAllowScreenTimeout()
	{
		return SDL_ScreenSaverEnabled();
	}

	bool System::SetAllowScreenTimeout(bool allow)
	{
		if (allow)
		{
			SDL_EnableScreenSaver();
		}
		else
		{
			SDL_DisableScreenSaver();
		}

		return allow;
	}

	bool System::ShowToast(const char *message, int duration, int gravity, int xoffset, int yoffset)
	{
#ifdef ANDROID
		return SDL_ShowAndroidToast(message, duration, gravity, xoffset, yoffset);
#else
		return false;
#endif
	}

	bool System::RequestPermission(const char *permission, value callback)
	{
#ifdef ANDROID
		return SDL_RequestAndroidPermission(permission, requestAndroidPermissionCallback, new AutoGCRoot(callback));
#else
		return false;
#endif
	}

	void System::OpenFile(const char *path)
	{
		SDL_OpenURL(path);
	}

	void System::OpenURL(const char *url, const char *target)
	{
		SDL_OpenURL(url);
	}

	value System::GetHint(const char *key)
	{
		std::string hintKey(key);

		if (hintKey.rfind("SDL_", 0) != 0)
		{
			hintKey = "SDL_" + hintKey;
		}

		const char *hint = SDL_GetHint(hintKey.c_str());

		if (!hint)
		{
			return alloc_null();
		}

		return alloc_string(hint);
	}

	void System::SetHint(const char *key, const char *hintValue)
	{
		std::string hintKey(key);

		if (hintKey.rfind("SDL_", 0) != 0)
		{
			hintKey = "SDL_" + hintKey;
		}

		SDL_SetHint(hintKey.c_str(), hintValue);
	}

	value System::GetPreferredLocales()
	{
		int count = 0;

		SDL_Locale **preferredLocales = SDL_GetPreferredLocales(&count);

		if (preferredLocales)
		{
			value values = alloc_array(count);

			for (int i = 0; i < count; i++)
			{
				if (!preferredLocales[i])
					continue;

				value value = alloc_empty_object();
				alloc_field(value, val_id("language"), alloc_string(preferredLocales[i]->language));
				alloc_field(value, val_id("country"), preferredLocales[i]->country ? alloc_string(preferredLocales[i]->country) : alloc_null());
				val_array_set_i(values, i, value);
			}

			SDL_free(preferredLocales);

			return values;
		}

		return alloc_null();
	}

	value System::GetDirectory(SystemDirectory type, const char *company, const char *title)
	{
		switch (type)
		{
			case APPLICATION:
			{
				const char *path = SDL_GetBasePath();

				if (path)
				{
					return alloc_string(path);
				}

				return alloc_null();
			}

			case APPLICATION_STORAGE:
			{
				char *prefPath = SDL_GetPrefPath(company, title);

				if (prefPath)
				{
					value result = alloc_string(prefPath);

					SDL_free(prefPath);

					return result;
				}

				return alloc_null();
			}

			case APPLICATION_EXTERNAL_STORAGE:
			{
#ifdef ANDROID
				const char *path = SDL_GetAndroidExternalStoragePath();

				if (path)
				{
					return alloc_string(path);
				}
#endif

				return alloc_null();
			}

			case DESKTOP:
			{
				const char *folder = SDL_GetUserFolder(SDL_FOLDER_DESKTOP);

				if (folder)
				{
					return alloc_string(folder);
				}

				return alloc_null();
			}

			case DOCUMENTS:
			{
				const char *folder = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);

				if (folder)
				{
					return alloc_string(folder);
				}

				return alloc_null();
			}

			case USER:
			{
				const char *folder = SDL_GetUserFolder(SDL_FOLDER_HOME);

				if (folder)
				{
					return alloc_string(folder);
				}

				return alloc_null();
			}

			case CACHE:
			{
				char *cachePath = SDL_GetCachePath(company, title);

				if (cachePath)
				{
					value result = alloc_string(cachePath);

					SDL_free(cachePath);

					return result;
				}

				return alloc_null();
			}
		}

		return alloc_null();
	}

	int System::GetNumDisplays()
	{
		int numDisplays;

		SDL_DisplayID *displays = SDL_GetDisplays(&numDisplays);

		SDL_free(displays);

		return numDisplays;
	}

	value System::GetDisplay(int id)
	{
		if (id == 0)
			id = SDL_GetPrimaryDisplay();

		const char *displayName = SDL_GetDisplayName(id);

		if (displayName == NULL)
		{
			return alloc_null();
		}

		value display = alloc_empty_object();

		alloc_field(display, val_id("name"), alloc_string(displayName));

		SDL_Rect bounds = {0, 0, 0, 0};

		SDL_GetDisplayBounds(id, &bounds);

		alloc_field(display, val_id("bounds"), Rectangle(bounds.x, bounds.y, bounds.w, bounds.h).Value());

		SDL_Rect usable = {0, 0, 0, 0};

		SDL_GetDisplayUsableBounds(id, &usable);

		alloc_field(display, val_id("safeArea"), Rectangle(usable.x, usable.y, usable.w, usable.h).Value());

		const SDL_DisplayMode *displayMode = SDL_GetDesktopDisplayMode(id);

		float pixelDensity = displayMode ? displayMode->pixel_density : 1.0f;

		float contentScale = SDL_GetDisplayContentScale(id);

		if (contentScale == 0.0f)
		{
			contentScale = 1.0f;
		}

#if defined(ANDROID) || defined(IPHONE)
		float dpi = pixelDensity * contentScale * 160.0f;
#else
		float dpi = pixelDensity * contentScale * 96.0f;
#endif

		alloc_field(display, val_id("dpi"), alloc_float(dpi));

		alloc_field(display, val_id("orientation"), alloc_int((int)SDL_GetCurrentDisplayOrientation(id)));

		DisplayMode mode;

		if (displayMode)
		{
			mode.height = displayMode->h;

			switch (displayMode->format)
			{
				case SDL_PIXELFORMAT_ARGB8888:

					mode.pixelFormat = ARGB32;
					break;

				case SDL_PIXELFORMAT_BGRA8888:
				case SDL_PIXELFORMAT_BGRX8888:

					mode.pixelFormat = BGRA32;
					break;

				default:

					mode.pixelFormat = RGBA32;
			}

			mode.refreshRate = displayMode->refresh_rate;
			mode.width = displayMode->w;

			alloc_field(display, val_id("currentMode"), mode.Value());
		}
		else
		{
			alloc_field(display, val_id("currentMode"), alloc_null());
		}

		int numDisplayModes;

		SDL_DisplayMode **displayModes = SDL_GetFullscreenDisplayModes(id, &numDisplayModes);

		value supportedModes = alloc_array(numDisplayModes);

		for (int i = 0; i < numDisplayModes; i++)
		{
			const SDL_DisplayMode *sdlDisplayMode = displayModes[i];

			mode.height = sdlDisplayMode->h;

			switch (sdlDisplayMode->format)
			{
				case SDL_PIXELFORMAT_ARGB8888:

					mode.pixelFormat = ARGB32;
					break;

				case SDL_PIXELFORMAT_BGRA8888:
				case SDL_PIXELFORMAT_BGRX8888:

					mode.pixelFormat = BGRA32;
					break;

				default:

					mode.pixelFormat = RGBA32;
			}

			mode.refreshRate = sdlDisplayMode->refresh_rate;

			mode.width = sdlDisplayMode->w;

			val_array_set_i(supportedModes, i, mode.Value());
		}

		alloc_field(display, val_id("supportedModes"), supportedModes);

		SDL_free(displayModes);

		return display;
	}

#ifdef HX_WINDOWS
	int System::GetWindowsConsoleMode(int handleType)
	{
		DWORD mode = 0;

		HANDLE handle = GetStdHandle((DWORD)handleType);

		if (handle)
		{
			GetConsoleMode(handle, &mode);
		}

		return mode;
	}

	bool System::SetWindowsConsoleMode(int handleType, int mode)
	{
		HANDLE handle = GetStdHandle((DWORD)handleType);

		if (handle)
		{
			return SetConsoleMode(handle, (DWORD)mode);
		}

		return false;
	}
#endif

} // namespace lime

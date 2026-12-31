#include <graphics/PixelFormat.h>
#include <math/Rectangle.h>
#include <system/DisplayMode.h>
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

	bool System::ShowToast(value message, int duration, int gravity, int xoffset, int yoffset)
	{
#ifdef ANDROID
		return SDL_ShowAndroidToast(val_string(message), duration, gravity, xoffset, yoffset);
#else
		return false;
#endif
	}

	bool System::RequestPermission(value permission, value callback)
	{
#ifdef ANDROID
		return SDL_RequestAndroidPermission(val_string(permission), requestAndroidPermissionCallback, new AutoGCRoot(callback));
#else
		return false;
#endif
	}

	void System::OpenFile(value path)
	{
		SDL_OpenURL(val_string(path));
	}

	void System::OpenURL(value url, value target)
	{
		SDL_OpenURL(val_string(url));
	}

	value System::GetHint(value key)
	{
		std::string hintKey(val_string(key));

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

	void System::SetHint(value key, value hintValue)
	{
		std::string hintKey(val_string(key));

		if (hintKey.rfind("SDL_", 0) != 0)
		{
			hintKey = "SDL_" + hintKey;
		}

		SDL_SetHint(hintKey.c_str(), !val_is_null(hintValue) ? val_string(hintValue) : NULL);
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

	value System::GetDirectory(SystemDirectory type, value company, value title)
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
				char *prefPath = SDL_GetPrefPath(val_string(company), val_string(title));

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
				char *cachePath = SDL_GetCachePath(val_string(company), val_string(title));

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

	bool System::GetDisplay(int id, value display)
	{
		if (id == 0)
			id = SDL_GetPrimaryDisplay();

		const char *displayName = SDL_GetDisplayName(id);

		if (displayName == NULL)
		{
			return false;
		}

		alloc_field(display, val_id("name"), alloc_string(displayName));

		SDL_Rect bounds = {0, 0, 0, 0};
		SDL_GetDisplayBounds(id, &bounds);
		Rectangle::Value(val_field(display, val_id("bounds")), bounds.x, bounds.y, bounds.w, bounds.h);

		SDL_Rect usable = bounds;
		SDL_GetDisplayUsableBounds(id, &usable);
		Rectangle::Value(val_field(display, val_id("safeArea")), usable.x, usable.y, usable.w, usable.h);

		alloc_field(display, val_id("contentScale"), alloc_float(SDL_GetDisplayContentScale(id)));
		alloc_field(display, val_id("orientation"), alloc_int((int)SDL_GetCurrentDisplayOrientation(id)));

		DisplayMode::Value(val_field(display, val_id("currentMode")), SDL_GetCurrentDisplayMode(id));

		return true;
	}

	value System::GetSupportedDisplayModes(int id)
	{
		if (id == 0)
			id = SDL_GetPrimaryDisplay();

		int count = 0;

		SDL_DisplayMode **modes = SDL_GetFullscreenDisplayModes(id, &count);

		value supportedModes = alloc_array(count);

		for (int i = 0; i < count; i++)
		{
			val_array_set_i(supportedModes, i, DisplayMode::Value(alloc_empty_object(), modes[i]));
		}

		SDL_free(modes);

		return supportedModes;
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

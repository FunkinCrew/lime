#pragma once
#include <functional>
#include <string>
#include <ui/Window.h>
#include <vector>

namespace lime
{

	class FileDialog
	{
	  public:
		static void OpenDirectory(Window *window, const char *title, std::function<void(const char *const *, int, int)> callback, const char *defaultPath, bool allowMultiple);
		static void OpenFile(Window *window, const char *title, std::function<void(const char *const *, int, int)> callback, const char **names, const char **patterns, int filterCount, const char *defaultPath, bool allowMultiple);
		static void SaveFile(Window *window, const char *title, std::function<void(const char *const *, int, int)> callback, const char **names, const char **patterns, int filterCount, const char *defaultPath);
	};

} // namespace lime

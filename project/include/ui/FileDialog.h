#pragma once

#include <ui/Window.h>

namespace lime
{

	class FileDialog
	{
	  public:
		static void OpenDirectory(Window *window, value title, value callback, value defaultPath, bool allowMultiple);
		static void OpenFile(Window *window, value title, value callback, value names, value patterns, int filterCount, value defaultPath, bool allowMultiple);
		static void SaveFile(Window *window, value title, value callback, value names, value patterns, int filterCount, value defaultPath);
	};

} // namespace lime

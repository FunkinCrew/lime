#pragma once

#include <graphics/PixelFormat.h>
#include <system/CFFI.h>

namespace lime
{

	struct DisplayMode
	{
		int width;
		int height;
		double refreshRate;

		DisplayMode();
		DisplayMode(value displayMode);
		DisplayMode(int width, int height, double refreshRate);

		value Value();
		value Value(value displayMode);
		static value Value(value displayMode, int width, int height, double refreshRate);
	};

} // namespace lime
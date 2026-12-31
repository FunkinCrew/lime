#pragma once

#include <graphics/PixelFormat.h>
#include <system/CFFI.h>

namespace lime
{

	class DisplayMode
	{
	  public:
		int width;
		int height;
		double refreshRate;

		DisplayMode();
		DisplayMode(value displayMode);
		DisplayMode(int width, int height, double refreshRate);

		value Value();
		value Value(value displayMode);
	};

} // namespace lime
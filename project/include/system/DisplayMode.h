#pragma once

#include <SDL3/SDL.h>
#include <system/CFFI.h>

namespace lime
{

	struct DisplayMode
	{
		int width;
		int height;
		double pixelDensity;
		double refreshRate;
		int refreshRateNumerator;
		int refreshRateDenominator;

		DisplayMode();
		DisplayMode(value displayMode);
		DisplayMode(const SDL_DisplayMode *mode);

		value Value();
		value Value(value displayMode);
		static value Value(value displayMode, const SDL_DisplayMode *mode);
	};

} // namespace lime

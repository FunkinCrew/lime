#include <system/DisplayMode.h>

namespace lime
{

	DisplayMode::DisplayMode()
	{
		this->width = 0;
		this->height = 0;
		this->pixelDensity = 1;
		this->refreshRate = 0;
		this->refreshRateNumerator = 0;
		this->refreshRateDenominator = 0;
	}

	DisplayMode::DisplayMode(value displayMode)
	{
		this->width = val_int(val_field(displayMode, val_id("width")));
		this->height = val_int(val_field(displayMode, val_id("height")));
		this->pixelDensity = val_number(val_field(displayMode, val_id("pixelDensity")));
		this->refreshRate = val_number(val_field(displayMode, val_id("refreshRate")));
		this->refreshRateNumerator = val_int(val_field(displayMode, val_id("refreshRateNumerator")));
		this->refreshRateDenominator = val_int(val_field(displayMode, val_id("refreshRateDenominator")));
	}

	DisplayMode::DisplayMode(const SDL_DisplayMode *mode) : DisplayMode()
	{
		if (mode)
		{
			this->width = mode->w;
			this->height = mode->h;
			this->pixelDensity = mode->pixel_density;
			this->refreshRate = mode->refresh_rate;
			this->refreshRateNumerator = mode->refresh_rate_numerator;
			this->refreshRateDenominator = mode->refresh_rate_denominator;
		}
	}

	value DisplayMode::Value()
	{
		return Value(alloc_empty_object());
	}

	value DisplayMode::Value(value displayMode)
	{
		alloc_field(displayMode, val_id("width"), alloc_int(width));
		alloc_field(displayMode, val_id("height"), alloc_int(height));
		alloc_field(displayMode, val_id("pixelDensity"), alloc_float(pixelDensity));
		alloc_field(displayMode, val_id("refreshRate"), alloc_float(refreshRate));
		alloc_field(displayMode, val_id("refreshRateNumerator"), alloc_int(refreshRateNumerator));
		alloc_field(displayMode, val_id("refreshRateDenominator"), alloc_int(refreshRateDenominator));

		return displayMode;
	}

	value DisplayMode::Value(value displayMode, const SDL_DisplayMode *mode)
	{
		return DisplayMode(mode).Value(displayMode);
	}

} // namespace lime

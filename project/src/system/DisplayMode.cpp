#include <system/DisplayMode.h>

namespace lime
{

	DisplayMode::DisplayMode()
	{
		this->width = 0;
		this->height = 0;
		this->refreshRate = 0;
	}

	DisplayMode::DisplayMode(value displayMode)
	{
		this->width = val_int(val_field(displayMode, val_id("width")));
		this->height = val_int(val_field(displayMode, val_id("height")));
		this->refreshRate = val_number(val_field(displayMode, val_id("refreshRate")));
	}

	DisplayMode::DisplayMode(int width, int height, double refreshRate)
	{
		this->width = width;
		this->height = height;
		this->refreshRate = refreshRate;
	}

	value DisplayMode::Value()
	{
		return Value(alloc_empty_object(), width, height, refreshRate);
	}

	value DisplayMode::Value(value displayMode)
	{
		return Value(displayMode, width, height, refreshRate);
	}

	value DisplayMode::Value(value displayMode, int width, int height, double refreshRate)
	{
		alloc_field(displayMode, val_id("width"), alloc_int(width));
		alloc_field(displayMode, val_id("height"), alloc_int(height));
		alloc_field(displayMode, val_id("refreshRate"), alloc_float(refreshRate));

		return displayMode;
	}

} // namespace lime
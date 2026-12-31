#pragma once

#include <system/CFFI.h>

namespace lime
{

	struct Rectangle
	{
		double height;
		double width;
		double x;
		double y;

		Rectangle();
		Rectangle(double x, double y, double width, double height);
		Rectangle(value rect);

		value Value();
		value Value(value rect);
		static value Value(value rect, double x, double y, double width, double height);
	};

} // namespace lime

#pragma once

#include <system/CFFI.h>

namespace lime
{

	struct Vector2
	{
		double x;
		double y;

		Vector2();
		Vector2(double x, double y);
		Vector2(value vec);

		value Value();
		value Value(value vec);
		static value Value(value vec, double x, double y);
	};

} // namespace lime

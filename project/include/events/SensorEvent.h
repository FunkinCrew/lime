#pragma once

#include <system/CFFI.h>

namespace lime
{

	struct SensorEvent
	{
		int id;
		double x;
		double y;
		double z;
		int type;

		static AutoGCRoot *callback;
		static AutoGCRoot *eventObject;

		SensorEvent();

		static void Dispatch(SensorEvent *event);
	};

} // namespace lime
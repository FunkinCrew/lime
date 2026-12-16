#pragma once

#include <system/CFFI.h>

namespace lime
{

	enum JoystickEventType
	{
		JOYSTICK_AXIS_MOVE,
		JOYSTICK_HAT_MOVE,
		JOYSTICK_BUTTON_DOWN,
		JOYSTICK_BUTTON_UP,
		JOYSTICK_CONNECT,
		JOYSTICK_DISCONNECT,
		JOYSTICK_SENSOR_UPDATE
	};

	struct JoystickEvent
	{
		int id;
		int index;
		JoystickEventType type;
		int eventValue;
		double x;
		double y;
		double timestamp;
		int sensor;
		double sensorX;
		double sensorY;
		double sensorZ;
		double sensorTimestamp;

		static AutoGCRoot *callback;
		static AutoGCRoot *eventObject;

		JoystickEvent();

		static void Dispatch(JoystickEvent *event);
	};

} // namespace lime
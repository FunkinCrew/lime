#pragma once

#include <system/CFFI.h>

namespace lime
{

	enum GamepadEventType
	{
		GAMEPAD_AXIS_MOVE,
		GAMEPAD_BUTTON_DOWN,
		GAMEPAD_BUTTON_UP,
		GAMEPAD_CONNECT,
		GAMEPAD_DISCONNECT,
		GAMEPAD_SENSOR_UPDATE
	};

	struct GamepadEvent
	{
		int axis;
		int button;
		int id;
		GamepadEventType type;
		double axisValue;
		double timestamp;
		int sensor;
		double sensorX;
		double sensorY;
		double sensorZ;
		double sensorTimestamp;

		static AutoGCRoot *callback;
		static AutoGCRoot *eventObject;

		GamepadEvent();

		static void Dispatch(GamepadEvent *event);
	};

} // namespace lime
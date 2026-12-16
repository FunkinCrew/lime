#include <events/GamepadEvent.h>
#include <system/CFFI.h>

namespace lime
{

	AutoGCRoot *GamepadEvent::callback = 0;
	AutoGCRoot *GamepadEvent::eventObject = 0;

	GamepadEvent::GamepadEvent()
	{
		axis = 0;
		axisValue = 0;
		button = 0;
		id = 0;
		type = GAMEPAD_AXIS_MOVE;
		timestamp = 0.0;
		sensor = 0;
		sensorX = 0.0;
		sensorY = 0.0;
		sensorZ = 0.0;
		sensorTimestamp = 0.0;
	}

	void GamepadEvent::Dispatch(GamepadEvent *event)
	{
		if (GamepadEvent::callback)
		{
			value object = GamepadEvent::eventObject->get();

			alloc_field(object, val_id("axis"), alloc_int(event->axis));
			alloc_field(object, val_id("button"), alloc_int(event->button));
			alloc_field(object, val_id("id"), alloc_int(event->id));
			alloc_field(object, val_id("type"), alloc_int(event->type));
			alloc_field(object, val_id("axisValue"), alloc_float(event->axisValue));
			alloc_field(object, val_id("timestamp"), alloc_float(event->timestamp));
			alloc_field(object, val_id("sensor"), alloc_int(event->sensor));
			alloc_field(object, val_id("sensorX"), alloc_float(event->sensorX));
			alloc_field(object, val_id("sensorY"), alloc_float(event->sensorY));
			alloc_field(object, val_id("sensorZ"), alloc_float(event->sensorZ));
			alloc_field(object, val_id("sensorTimestamp"), alloc_float(event->sensorTimestamp));

			val_call0(GamepadEvent::callback->get());
		}
	}

} // namespace lime
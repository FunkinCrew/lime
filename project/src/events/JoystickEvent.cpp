#include <events/JoystickEvent.h>
#include <system/CFFI.h>

namespace lime
{

	AutoGCRoot *JoystickEvent::callback = 0;
	AutoGCRoot *JoystickEvent::eventObject = 0;

	JoystickEvent::JoystickEvent()
	{
		id = 0;
		index = 0;
		eventValue = 0;
		x = 0;
		y = 0;
		type = JOYSTICK_AXIS_MOVE;
		timestamp = 0.0;
		sensor = 0;
		sensorX = 0.0;
		sensorY = 0.0;
		sensorZ = 0.0;
		sensorTimestamp = 0.0;
	}

	void JoystickEvent::Dispatch(JoystickEvent *event)
	{
		if (JoystickEvent::callback)
		{
			value object = JoystickEvent::eventObject->get();

			alloc_field(object, val_id("id"), alloc_int(event->id));
			alloc_field(object, val_id("index"), alloc_int(event->index));
			alloc_field(object, val_id("type"), alloc_int(event->type));
			alloc_field(object, val_id("eventValue"), alloc_int(event->eventValue));
			alloc_field(object, val_id("x"), alloc_float(event->x));
			alloc_field(object, val_id("y"), alloc_float(event->y));
			alloc_field(object, val_id("timestamp"), alloc_float(event->timestamp));
			alloc_field(object, val_id("sensor"), alloc_int(event->sensor));
			alloc_field(object, val_id("sensorX"), alloc_float(event->sensorX));
			alloc_field(object, val_id("sensorY"), alloc_float(event->sensorY));
			alloc_field(object, val_id("sensorZ"), alloc_float(event->sensorZ));
			alloc_field(object, val_id("sensorTimestamp"), alloc_float(event->sensorTimestamp));

			val_call0(JoystickEvent::callback->get());
		}
	}

} // namespace lime
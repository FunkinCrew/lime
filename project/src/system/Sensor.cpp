#include <SDL3/SDL.h>
#include <system/Sensor.h>

namespace lime
{

	value Sensor::GetDevices()
	{
		int count = 0;

		SDL_SensorID *sensors = SDL_GetSensors(&count);

		if (!sensors)
		{
			return alloc_null();
		}

		value values = alloc_array(count);

		for (int i = 0; i < count; i++)
		{
			val_array_set_i(values, i, alloc_int(sensors[i]));
		}

		SDL_free(sensors);

		return values;
	}

	bool Sensor::Open(int id)
	{
		SDL_Sensor *sensor = SDL_OpenSensor(id);

		if (!sensor)
			return false;

		return true;
	}

	bool Sensor::Close(int id)
	{
		SDL_Sensor *sensor = SDL_GetSensorFromID(id);

		if (!sensor)
			return false;

		SDL_CloseSensor(sensor);

		return true;
	}

	value Sensor::GetDeviceName(int id)
	{
		const char *name = SDL_GetSensorNameForID(id);

		if (name)
		{
			return alloc_string(name);
		}

		return alloc_null();
	}

	int Sensor::GetDeviceType(int id)
	{
		return (int)SDL_GetSensorTypeForID(id);
	}

} // namespace lime

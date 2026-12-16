#include <map>
#include <SDL3/SDL.h>
#include <ui/Joystick.h>

namespace lime
{
	bool Joystick::Connect(int id)
	{
		SDL_Joystick *joystick = SDL_OpenJoystick(id);

		if (!joystick)
			return false;

		return true;
	}

	bool Joystick::Disconnect(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		SDL_CloseJoystick(joystick);

		return true;
	}

	char *Joystick::GetDeviceGUID(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return nullptr;

		char *guid = new char[64];
		SDL_GUIDToString(SDL_GetJoystickGUID(joystick), guid, 64);
		return guid;
	}

	const char *Joystick::GetDeviceName(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return nullptr;

		return SDL_GetJoystickName(joystick);
	}

	int Joystick::GetDeviceType(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return SDL_JOYSTICK_TYPE_UNKNOWN;

		return (int)SDL_GetJoystickType(joystick);
	}

	value Joystick::GetPowerInfo(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return alloc_null();

		int percent = 0;

		SDL_PowerState state = SDL_GetJoystickPowerInfo(joystick, &percent);

		value powerInfo = alloc_empty_object();

		alloc_field(powerInfo, val_id("percent"), alloc_int(percent));

		alloc_field(powerInfo, val_id("state"), alloc_int(state));

		return powerInfo;
	}

	int Joystick::GetNumAxes(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return 0;

		return SDL_GetNumJoystickAxes(joystick);
	}

	int Joystick::GetNumButtons(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return 0;

		return SDL_GetNumJoystickButtons(joystick);
	}

	int Joystick::GetNumHats(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return 0;

		return SDL_GetNumJoystickHats(joystick);
	}

	bool Joystick::HasRumble(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		return SDL_GetBooleanProperty(SDL_GetJoystickProperties(joystick), SDL_PROP_JOYSTICK_CAP_RUMBLE_BOOLEAN, false);
	}

	bool Joystick::Rumble(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		lowFrequencyRumble = (lowFrequencyRumble < 0.0) ? 0.0 : (lowFrequencyRumble > 1.0) ? 1.0 : lowFrequencyRumble;
		highFrequencyRumble = (highFrequencyRumble < 0.0) ? 0.0 : (highFrequencyRumble > 1.0) ? 1.0 : highFrequencyRumble;

		return SDL_RumbleJoystick(joystick, static_cast<Uint16>(lowFrequencyRumble * 0xFFFF), static_cast<Uint16>(highFrequencyRumble * 0xFFFF), duration);
	}

	bool Joystick::HasRumbleTriggers(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		return SDL_GetBooleanProperty(SDL_GetJoystickProperties(joystick), SDL_PROP_JOYSTICK_CAP_TRIGGER_RUMBLE_BOOLEAN, false);
	}

	bool Joystick::RumbleTriggers(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		lowFrequencyRumble = (lowFrequencyRumble < 0.0) ? 0.0 : (lowFrequencyRumble > 1.0) ? 1.0 : lowFrequencyRumble;
		highFrequencyRumble = (highFrequencyRumble < 0.0) ? 0.0 : (highFrequencyRumble > 1.0) ? 1.0 : highFrequencyRumble;

		return SDL_RumbleJoystickTriggers(joystick, static_cast<Uint16>(lowFrequencyRumble * 0xFFFF), static_cast<Uint16>(highFrequencyRumble * 0xFFFF), duration);
	}

	bool Joystick::HasRGBLED(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		return SDL_GetBooleanProperty(SDL_GetJoystickProperties(joystick), SDL_PROP_JOYSTICK_CAP_RGB_LED_BOOLEAN, false);
	}

	bool Joystick::HasMonoLED(int id)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		return SDL_GetBooleanProperty(SDL_GetJoystickProperties(joystick), SDL_PROP_JOYSTICK_CAP_MONO_LED_BOOLEAN, false);
	}

	bool Joystick::SetLED(int id, int red, int green, int blue)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		red = (red < 0) ? 0 : (red > 255) ? 255 : red;
		green = (green < 0) ? 0 : (green > 255) ? 255 : green;
		blue = (blue < 0) ? 0 : (blue > 255) ? 255 : blue;

		return SDL_SetJoystickLED(joystick, red, green, blue);
	}

	bool Joystick::HasSensor(int id, int type)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		return SDL_JoystickHasSensor(joystick, (SDL_SensorType)type);
	}

	bool Joystick::SetSensorEnabled(int id, int type, bool enabled)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		return SDL_SetJoystickSensorEnabled(joystick, (SDL_SensorType)type, enabled);
	}

	bool Joystick::IsSensorEnabled(int id, int type)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return false;

		return SDL_JoystickSensorEnabled(joystick, (SDL_SensorType)type);
	}

	float Joystick::GetSensorDataRate(int id, int type)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return 0.0f;

		return SDL_GetJoystickSensorDataRate(joystick, (SDL_SensorType)type);
	}

	value Joystick::GetSensorData(int id, int type)
	{
		SDL_Joystick *joystick = SDL_GetJoystickFromID(id);

		if (!joystick)
			return alloc_null();

		float data[3] = {0.0f, 0.0f, 0.0f};

		if (!SDL_GetJoystickSensorData(joystick, (SDL_SensorType)type, data, 3))
			return alloc_null();

		value result = alloc_array(3);

		for (int i = 0; i < 3; i++)
		{
			val_array_set_i(result, i, alloc_float(data[i]));
		}

		return result;
	}

} // namespace lime

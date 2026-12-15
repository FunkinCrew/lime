#include <SDL3/SDL.h>
#include <ui/Gamepad.h>

namespace lime
{
	bool Gamepad::Connect(int id)
	{
		if (!SDL_IsGamepad(id))
			return false;

		SDL_Gamepad *gameController = SDL_OpenGamepad(id);

		if (!gameController)
			return false;

		return true;
	}

	bool Gamepad::Disconnect(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return false;

		SDL_CloseGamepad(gameController);

		return true;
	}

	void Gamepad::AddMapping(const char *content)
	{
		SDL_AddGamepadMapping(content);
	}

	char *Gamepad::GetDeviceGUID(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return nullptr;

		char *guid = new char[64];
		SDL_GUIDToString(SDL_GetGamepadGUIDForID(id), guid, 64);
		return guid;
	}

	const char *Gamepad::GetDeviceName(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return nullptr;

		return SDL_GetGamepadName(gameController);
	}

	int Gamepad::GetDeviceType(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return SDL_GAMEPAD_TYPE_UNKNOWN;

		return (int)SDL_GetGamepadType(gameController);
	}

	int Gamepad::GetButtonLabel(int id, int button)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return SDL_GAMEPAD_BUTTON_LABEL_UNKNOWN;

		return (int)SDL_GetGamepadButtonLabel(gameController, (SDL_GamepadButton)button);
	}

	value Gamepad::GetPowerInfo(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return alloc_null();

		int percent = 0;

		SDL_PowerState state = SDL_GetGamepadPowerInfo(gameController, &percent);

		value powerInfo = alloc_empty_object();

		alloc_field(powerInfo, val_id("percent"), alloc_int(percent));

		alloc_field(powerInfo, val_id("state"), alloc_int(state));

		return powerInfo;
	}

	bool Gamepad::HasRumble(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return false;

		return SDL_GetBooleanProperty(SDL_GetGamepadProperties(gameController), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false);
	}

	bool Gamepad::Rumble(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return false;

		lowFrequencyRumble = (lowFrequencyRumble < 0.0) ? 0.0 : (lowFrequencyRumble > 1.0) ? 1.0 : lowFrequencyRumble;
		highFrequencyRumble = (highFrequencyRumble < 0.0) ? 0.0 : (highFrequencyRumble > 1.0) ? 1.0 : highFrequencyRumble;

		return SDL_RumbleGamepad(gameController, static_cast<Uint16>(lowFrequencyRumble * 0xFFFF), static_cast<Uint16>(highFrequencyRumble * 0xFFFF), duration);
	}

	bool Gamepad::HasRumbleTriggers(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return false;

		return SDL_GetBooleanProperty(SDL_GetGamepadProperties(gameController), SDL_PROP_GAMEPAD_CAP_TRIGGER_RUMBLE_BOOLEAN, false);
	}

	bool Gamepad::RumbleTriggers(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return false;

		lowFrequencyRumble = (lowFrequencyRumble < 0.0) ? 0.0 : (lowFrequencyRumble > 1.0) ? 1.0 : lowFrequencyRumble;
		highFrequencyRumble = (highFrequencyRumble < 0.0) ? 0.0 : (highFrequencyRumble > 1.0) ? 1.0 : highFrequencyRumble;

		return SDL_RumbleGamepadTriggers(gameController, static_cast<Uint16>(lowFrequencyRumble * 0xFFFF), static_cast<Uint16>(highFrequencyRumble * 0xFFFF), duration);
	}

	bool Gamepad::HasRGBLED(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return false;

		return SDL_GetBooleanProperty(SDL_GetGamepadProperties(gameController), SDL_PROP_GAMEPAD_CAP_RGB_LED_BOOLEAN, false);
	}

	bool Gamepad::HasMonoLED(int id)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return false;

		return SDL_GetBooleanProperty(SDL_GetGamepadProperties(gameController), SDL_PROP_GAMEPAD_CAP_MONO_LED_BOOLEAN, false);
	}

	bool Gamepad::SetLED(int id, int red, int green, int blue)
	{
		SDL_Gamepad *gameController = SDL_GetGamepadFromID(id);

		if (!gameController)
			return false;

		red = (red < 0) ? 0 : (red > 255) ? 255 : red;
		green = (green < 0) ? 0 : (green > 255) ? 255 : green;
		blue = (blue < 0) ? 0 : (blue > 255) ? 255 : blue;

		return SDL_SetGamepadLED(gameController, red, green, blue);
	}

} // namespace lime

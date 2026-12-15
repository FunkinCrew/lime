package lime.ui;

enum abstract JoystickType(Int) from Int to Int from UInt to UInt
{
	var UNKNOWN = 0;
	var GAMEPAD = 1;
	var WHEEL = 2;
	var ARCADE_STICK = 3;
	var FLIGHT_STICK = 4;
	var DANCE_PAD = 5;
	var GUITAR = 6;
	var DRUM_KIT = 7;
	var ARCADE_PAD = 8;
	var THROTTLE = 9;

	public inline function toString():String
	{
		return switch (this)
		{
			case UNKNOWN: "UNKNOWN";
			case GAMEPAD: "GAMEPAD";
			case WHEEL: "WHEEL";
			case ARCADE_STICK: "ARCADE_STICK";
			case FLIGHT_STICK: "FLIGHT_STICK";
			case DANCE_PAD: "DANCE_PAD";
			case GUITAR: "GUITAR";
			case DRUM_KIT: "DRUM_KIT";
			case ARCADE_PAD: "ARCADE_PAD";
			case THROTTLE: "THROTTLE";
			default: "UNKNOWN (" + this + ")";
		}
	}
}

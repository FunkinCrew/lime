package lime.ui;

enum abstract GamepadType(Int) from Int to Int from UInt to UInt
{
	var UNKNOWN = 0;
	var STANDARD = 1;
	var XBOX360 = 2;
	var XBOXONE = 3;
	var PS3 = 4;
	var PS4 = 5;
	var PS5 = 6;
	var NINTENDO_SWITCH_PRO = 7;
	var NINTENDO_SWITCH_JOYCON_LEFT = 8;
	var NINTENDO_SWITCH_JOYCON_RIGHT = 9;
	var NINTENDO_SWITCH_JOYCON_PAIR = 10;
	var GAMECUBE = 11;
	var STEAM = 12;
	var NES = 13;
	var SNES = 14;
	var N64 = 15;
	var WII = 16;
	var SEGA_GENESIS = 17;

	public inline function toString():String
	{
		return switch (this)
		{
			case UNKNOWN: "UNKNOWN";
			case STANDARD: "STANDARD";
			case XBOX360: "XBOX360";
			case XBOXONE: "XBOXONE";
			case PS3: "PS3";
			case PS4: "PS4";
			case PS5: "PS5";
			case NINTENDO_SWITCH_PRO: "NINTENDO_SWITCH_PRO";
			case NINTENDO_SWITCH_JOYCON_LEFT: "NINTENDO_SWITCH_JOYCON_LEFT";
			case NINTENDO_SWITCH_JOYCON_RIGHT: "NINTENDO_SWITCH_JOYCON_RIGHT";
			case NINTENDO_SWITCH_JOYCON_PAIR: "NINTENDO_SWITCH_JOYCON_PAIR";
			case GAMECUBE: "GAMECUBE";
			case STEAM: "STEAM";
			case NES: "NES";
			case SNES: "SNES";
			case N64: "N64";
			case WII: "WII";
			case SEGA_GENESIS: "SEGA_GENESIS";
			default: "UNKNOWN (" + this + ")";
		}
	}
}

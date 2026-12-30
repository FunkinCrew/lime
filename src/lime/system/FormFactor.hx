package lime.system;

enum abstract FormFactor(Int) from Int to Int from UInt to UInt
{
	var UNKNOWN = 0;
	var DESKTOP = 1;
	var LAPTOP = 2;
	var PHONE = 3;
	var TABLET = 4;
	var CONSOLE = 5;
	var HANDHELD = 6;
	var WATCH = 7;
	var TV = 8;
	var HEADSET = 9;
	var CAR = 10;

	public inline function toString():String
	{
		return switch (this)
		{
			case UNKNOWN: "UNKNOWN";
			case DESKTOP: "DESKTOP";
			case LAPTOP: "LAPTOP";
			case PHONE: "PHONE";
			case TABLET: "TABLET";
			case CONSOLE: "CONSOLE";
			case HANDHELD: "HANDHELD";
			case WATCH: "WATCH";
			case TV: "TV";
			case HEADSET: "HEADSET";
			case CAR: "CAR";
			default: "UNKNOWN (" + this + ")";
		}
	}
}

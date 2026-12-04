package lime.system;

enum abstract PowerState(Int)
{
	var ERROR = -1;
	var UNKNOWN = 0;
	var ON_BATTERY = 1;
	var NO_BATTERY = 2;
	var CHARGING = 3;
	var CHARGED = 4;
}

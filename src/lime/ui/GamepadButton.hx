package lime.ui;

enum abstract GamepadButton(Int) from Int to Int from UInt to UInt
{
	var INVALID = -1;
	var SOUTH = 0;
	var EAST = 1;
	var WEST = 2;
	var NORTH = 3;
	var BACK = 4;
	var GUIDE = 5;
	var START = 6;
	var LEFT_STICK = 7;
	var RIGHT_STICK = 8;
	var LEFT_SHOULDER = 9;
	var RIGHT_SHOULDER = 10;
	var DPAD_UP = 11;
	var DPAD_DOWN = 12;
	var DPAD_LEFT = 13;
	var DPAD_RIGHT = 14;
	var RIGHT_PADDLE1 = 16;
	var LEFT_PADDLE1 = 17;
	var RIGHT_PADDLE2 = 18;
	var LEFT_PADDLE2 = 19;
	var TOUCHPAD = 20;
	var MISC1 = 15;
	var MISC2 = 21;
	var MISC3 = 22;
	var MISC4 = 23;
	var MISC5 = 24;
	var MISC6 = 25;

	public inline function toString():String
	{
		return switch (this)
		{
			case INVALID: "INVALID";
			case SOUTH: "SOUTH";
			case EAST: "EAST";
			case WEST: "WEST";
			case NORTH: "NORTH";
			case BACK: "BACK";
			case GUIDE: "GUIDE";
			case START: "START";
			case LEFT_STICK: "LEFT_STICK";
			case RIGHT_STICK: "RIGHT_STICK";
			case LEFT_SHOULDER: "LEFT_SHOULDER";
			case RIGHT_SHOULDER: "RIGHT_SHOULDER";
			case DPAD_UP: "DPAD_UP";
			case DPAD_DOWN: "DPAD_DOWN";
			case DPAD_LEFT: "DPAD_LEFT";
			case DPAD_RIGHT: "DPAD_RIGHT";
			case MISC1: "MISC1";
			case RIGHT_PADDLE1: "RIGHT_PADDLE1";
			case LEFT_PADDLE1: "LEFT_PADDLE1";
			case RIGHT_PADDLE2: "RIGHT_PADDLE2";
			case LEFT_PADDLE2: "LEFT_PADDLE2";
			case TOUCHPAD: "TOUCHPAD";
			case MISC2: "MISC2";
			case MISC3: "MISC3";
			case MISC4: "MISC4";
			case MISC5: "MISC5";
			case MISC6: "MISC6";
			default: "UNKNOWN (" + this + ")";
		}
	}
}

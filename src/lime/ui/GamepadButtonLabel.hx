package lime.ui;

enum abstract GamepadButtonLabel(Int) from Int to Int from UInt to UInt
{
	var UNKNOWN = 0;
	var A = 1;
	var B = 2;
	var X = 3;
	var Y = 4;
	var CROSS = 5;
	var CIRCLE = 6;
	var SQUARE = 7;
	var TRIANGLE = 8;

	public inline function toString():String
	{
		return switch (this)
		{
			case UNKNOWN: "UNKNOWN";
			case A: "A";
			case B: "B";
			case X: "X";
			case Y: "Y";
			case CROSS: "CROSS";
			case CIRCLE: "CIRCLE";
			case SQUARE: "SQUARE";
			case TRIANGLE: "TRIANGLE";
			default: "UNKNOWN (" + this + ")";
		}
	}
}

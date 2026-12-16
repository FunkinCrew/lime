package lime.system;

enum abstract SensorType(Int) from Int to Int
{
	var INVALID = -1;
	var UNKNOWN = 0;
	var ACCEL = 1;
	var GYRO = 2;
	var ACCEL_L = 3;
	var GYRO_L = 4;
	var ACCEL_R = 5;
	var GYRO_R = 6;

	public inline function toString():String
	{
		return switch (this)
		{
			case INVALID: "INVALID";
			case UNKNOWN: "UNKNOWN";
			case ACCEL: "ACCEL";
			case GYRO: "GYRO";
			case ACCEL_L: "ACCEL_L";
			case GYRO_L: "GYRO_L";
			case ACCEL_R: "ACCEL_R";
			case GYRO_R: "GYRO_R";
			default: "UNKNOWN (" + this + ")";
		}
	}
}

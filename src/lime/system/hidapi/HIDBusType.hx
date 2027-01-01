package lime.system.hidapi;

enum abstract HIDBusType(Int) from Int to Int from UInt to UInt
{
	var UNKNOWN = 0x00;
	var USB = 0x01;
	var BLUETOOTH = 0x02;
	var I2C = 0x03;
	var SPI = 0x04;

	public inline function toString():String
	{
		return switch (this)
		{
			case UNKNOWN: "UNKNOWN";
			case USB: "USB";
			case BLUETOOTH: "BLUETOOTH";
			case I2C: "I2C";
			case SPI: "SPI";
			default: "UNKNOWN (" + this + ")";
		}
	}
}

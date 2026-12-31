package lime.system;

class DisplayMode
{
	public var width(default, null):Int;

	public var height(default, null):Int;

	public var pixelDensity(default, null):Float;

	public var refreshRate(default, null):Float;

	public var refreshRateNumerator(default, null):Int;

	public var refreshRateDenominator(default, null):Int;

	public function new(width:Int = 0, height:Int = 0, refreshRate:Float = 0, pixelDensity:Float = 1, refreshRateNumerator:Int = 0,
			refreshRateDenominator:Int = 0):Void
	{
		this.width = width;
		this.height = height;
		this.pixelDensity = pixelDensity;
		this.refreshRate = refreshRate;
		this.refreshRateNumerator = refreshRateNumerator;
		this.refreshRateDenominator = refreshRateDenominator;
	}
}

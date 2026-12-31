package lime.system;

class DisplayMode
{
	/** The width of the display mode. */
	public var width(default, null):Int;

	/** The height of the display mode. */
	public var height(default, null):Int;

	/** The scale converting size to pixels (e.g. a 1920x1080 mode with 2.0 scale would have 3840x2160 pixels). */
	public var pixelDensity(default, null):Float;

	/** The refresh rate, or 0 if unspecified. */
	public var refreshRate(default, null):Float;

	/** The precise refresh rate numerator, or 0 if unspecified. */
	public var refreshRateNumerator(default, null):Int;

	/** The precise refresh rate denominator. */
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

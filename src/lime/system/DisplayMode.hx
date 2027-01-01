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

	@:noCompletion
	private function new() {}

	public static function fromDynamic(object:Dynamic):DisplayMode
	{
		if (object != null)
		{
			final result:DisplayMode = new DisplayMode();
			result.width = object.width;
			result.height = object.height;
			result.pixelDensity = object.pixelDensity;
			result.refreshRate = object.refreshRate;
			result.refreshRateNumerator = object.refreshRateNumerator;
			result.refreshRateDenominator = object.refreshRateDenominator;
			return result;
		}

		return null;
	}
}

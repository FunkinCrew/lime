package lime.system;

import lime.math.Rectangle;

class Display
{
	public var id(default, null):Int;
	public var name(default, null):String;
	public var bounds(default, null):Rectangle;
	public var safeArea(default, null):Rectangle;
	public var contentScale(default, null):Float;
	public var orientation(default, null):Orientation;
	public var currentMode(default, null):DisplayMode;
	public var supportedModes(default, null):Array<DisplayMode>;
	public var dpi(get, never):Float;

	private function new():Void
	{
		id = 0;
		name = "Generic Display";
		bounds = new Rectangle();
		safeArea = new Rectangle();
		contentScale = 1;
		orientation = UNKNOWN;
		currentMode = new DisplayMode();
		supportedModes = [];
	}

	private function get_dpi():Float
	{
		#if mobile
		return contentScale * currentMode.pixelDensity * 160;
		#else
		return contentScale * currentMode.pixelDensity * 96;
		#end
	}
}

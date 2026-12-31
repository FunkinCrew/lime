package lime.system;

class DisplayMode
{
	public var width(default, null):Int;
	public var height(default, null):Int;
	public var refreshRate(default, null):Float;

	@:noCompletion private function new(width:Int, height:Int, refreshRate:Float):Void
	{
		this.width = width;
		this.height = height;
		this.refreshRate = refreshRate;
	}
}

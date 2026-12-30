package lime.system;

class DisplayMode
{
	public var width(default, null):Int;
	public var height(default, null):Int;
	public var refreshRate(default, null):Int;

	@:noCompletion private function new(width:Int, height:Int, refreshRate:Int):Void
	{
		this.width = width;
		this.height = height;
		this.refreshRate = refreshRate;
	}
}

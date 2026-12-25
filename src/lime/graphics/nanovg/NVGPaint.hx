package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
class NVGPaint
{
	public var xform:Array<Float>;
	public var extent:Array<Float>;
	public var radius:Float;
	public var feather:Float;
	public var innerColor:NVGColor;
	public var outerColor:NVGColor;
	public var image:Int;

	public function new():Void
	{
		xform = [0, 0, 0, 0, 0, 0];
		extent = [0, 0];
		radius = 0;
		feather = 0;
		innerColor = new NVGColor();
		outerColor = new NVGColor();
		image = 0;
	}
}
#end

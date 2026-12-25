package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
class NVGTextRow
{
	public var start:String;
	public var end:String;
	public var next:String;
	public var width:Float;
	public var minx:Float;
	public var maxx:Float;

	public function new():Void
	{
		start = "";
		end = "";
		next = "";
		width = 0;
		minx = 0;
		maxx = 0;
	}
}
#end

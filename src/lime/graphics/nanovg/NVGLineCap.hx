package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
enum abstract NVGLineCap(Int) from Int to Int from UInt to UInt
{
	var BUTT = 0;
	var ROUND = 1;
	var SQUARE = 2;
	var BEVEL = 3;
	var MITER = 4;
}
#end

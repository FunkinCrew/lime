package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
enum abstract NVGFontHinting(Int) from Int to Int from UInt to UInt
{
	var LIGHT = 0;
	var NORMAL = 1;
	var NONE = 2;
}
#end

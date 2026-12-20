package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
enum abstract NVGWinding(Int) from Int to Int from UInt to UInt
{
	var CCW = 1;
	var CW = 2;
}
#end

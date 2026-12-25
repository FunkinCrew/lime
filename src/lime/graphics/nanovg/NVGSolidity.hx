package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
enum abstract NVGSolidity(Int) from Int to Int from UInt to UInt
{
	var SOLID = 1;
	var HOLE = 2;
}
#end

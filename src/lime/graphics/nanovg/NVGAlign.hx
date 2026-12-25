package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
enum abstract NVGAlign(Int) from Int to Int from UInt to UInt
{
	var LEFT = 0x01;
	var CENTER = 0x02;
	var RIGHT = 0x04;
	var TOP = 0x08;
	var MIDDLE = 0x10;
	var BOTTOM = 0x20;
	var BASELINE = 0x40;
}
#end

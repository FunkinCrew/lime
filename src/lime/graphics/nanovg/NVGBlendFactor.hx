package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
enum abstract NVGBlendFactor(Int) from Int to Int from UInt to UInt
{
	var ZERO = 0x001;
	var ONE = 0x002;
	var SRC_COLOR = 0x004;
	var ONE_MINUS_SRC_COLOR = 0x008;
	var DST_COLOR = 0x010;
	var ONE_MINUS_DST_COLOR = 0x020;
	var SRC_ALPHA = 0x040;
	var ONE_MINUS_SRC_ALPHA = 0x080;
	var DST_ALPHA = 0x100;
	var ONE_MINUS_DST_ALPHA = 0x200;
	var SRC_ALPHA_SATURATE = 0x400;
}
#end

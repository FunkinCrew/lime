package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
enum abstract NVGCompositeOperation(Int) from Int to Int from UInt to UInt
{
	var SOURCE_OVER = 0;
	var SOURCE_IN = 1;
	var SOURCE_OUT = 2;
	var ATOP = 3;
	var DESTINATION_OVER = 4;
	var DESTINATION_IN = 5;
	var DESTINATION_OUT = 6;
	var DESTINATION_ATOP = 7;
	var LIGHTER = 8;
	var COPY = 9;
	var XOR = 10;
}
#end

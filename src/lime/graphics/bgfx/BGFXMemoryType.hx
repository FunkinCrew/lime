package lime.graphics.bgfx;

enum abstract BGFXMemoryType(Int) from Int to Int
{
	var TEXTURE = 0;
	var RENDER_TARGET = 1;
	var BUFFER = 2;
	var UNIFORM_BUFFER = 3;
	var STAGING = 4;
	var SWAP_CHAIN = 5;
	var INTERNAL = 6;
}

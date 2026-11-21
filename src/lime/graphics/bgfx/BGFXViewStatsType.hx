package lime.graphics.bgfx;

enum abstract BGFXViewStatsType(Int) from Int to Int
{
	var BLIT = 0;
	var COMPUTE = 1;
	var DRAW = 2;
}

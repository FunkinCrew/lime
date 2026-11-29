package lime.media.filters.bridge;

import lime.utils.Float32Array;

/**
	The `BridgeFilterProcessor` class is the base class for code that processes the frames of a `BridgeFilter`, and does nothing by default.
**/
class BridgeFilterProcessor
{
	/**
		Creates a new `BridgeFilterProcessor` instance.
	**/
	public function new():Void {}

	/**
		Processes `frameCount` interleaved 32-bit float frames in place, on the worker thread.
	**/
	public function process(frames:Float32Array, frameCount:Int, channels:Int, sampleRate:Int):Void {}
}

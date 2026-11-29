package lime.media.miniaudio.nodes;

#if (!lime_doc_gen || lime_miniaudio)
class MABridgeNodeConfig
{
	public static function init(channels:Int, sampleRate:Int):MABridgeNodeConfig
	{
		final config:MABridgeNodeConfig = new MABridgeNodeConfig();
		config.channels = channels;
		config.sampleRate = sampleRate;
		return config;
	}

	public var channels:Int;
	public var sampleRate:Int;
	public var sizeInFrames:Int;
	public var prefillFrames:Int;
	public var bypassOnUnderrun:Bool;

	public function new():Void
	{
		channels = 0;
		sampleRate = 0;
		sizeInFrames = 8192;
		prefillFrames = 1024;
		bypassOnUnderrun = false;
	}

	public function toDynamicObject():Dynamic
	{
		return {
			channels: channels,
			sampleRate: sampleRate,
			sizeInFrames: sizeInFrames,
			prefillFrames: prefillFrames,
			bypassOnUnderrun: bypassOnUnderrun
		}
	}
}
#end

package lime.media.miniaudio.nodes;

#if (!lime_doc_gen || lime_miniaudio)
class MAHpfNodeConfig
{
	public static function init(channels:Int, sampleRate:Int, cutoffFrequency:Float, order:Int):MAHpfNodeConfig
	{
		final config:MAHpfNodeConfig = new MAHpfNodeConfig();
		config.channels = channels;
		config.sampleRate = sampleRate;
		config.cutoffFrequency = cutoffFrequency;
		config.order = order;
		return config;
	}

	public var channels:Int;
	public var sampleRate:Int;
	public var cutoffFrequency:Float;
	public var order:Int;

	public function new():Void
	{
		channels = 0;
		sampleRate = 0;
		cutoffFrequency = 0;
		order = 0;
	}
}
#end

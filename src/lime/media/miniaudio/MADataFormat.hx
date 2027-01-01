package lime.media.miniaudio;

#if (!lime_doc_gen || lime_miniaudio)
class MADataFormat
{
	public var format(default, null):MAFormat;
	public var channels(default, null):Int;
	public var sampleRate(default, null):Int;
	public var channelMap(default, null):Array<MAChannel>;

	@:noCompletion
	private function new():Void {}

	public static function fromDynamic(object:Dynamic):MADataFormat
	{
		if (object != null)
		{
			var result:MADataFormat = new MADataFormat();
			result.format = object.format;
			result.channels = object.channels;
			result.sampleRate = object.sampleRate;
			result.channelMap = object.sampleRate;
			return result;
		}

		return null;
	}
}
#end

package lime.media.miniaudio;

#if (!lime_doc_gen || lime_miniaudio)
import lime.system.CFFIPointer;

class MAEngineConfig
{
	public static inline function init():MAEngineConfig
	{
		return new MAEngineConfig();
	}

	public var pLog:MALog;
	public var listenerCount:Int;
	public var channels:Int;
	public var channelMixMode:MAChannelMixMode;
	public var sampleRate:Int;
	public var periodSizeInFrames:Int;
	public var periodSizeInMilliseconds:Int;
	public var periods:Int;
	public var spatializationVolumeSmoothTimeInFrames:Int;
	public var spatializationVolumeSmoothTimeInMilliseconds:Int;
	public var defaultVolumeSmoothTimeInFrames:Int;
	public var preMixStackSizeInBytes:Int;
	public var noAutoStart:Bool;
	public var noDevice:Bool;
	public var noClip:Bool;

	public function new():Void
	{
		pLog = null;
		listenerCount = 0;
		channels = 0;
		channelMixMode = MA_CHANNEL_MIX_MODE_RECTANGULAR;
		sampleRate = 0;
		periodSizeInFrames = 0;
		periodSizeInMilliseconds = 0;
		periods = 0;
		spatializationVolumeSmoothTimeInFrames = 0;
		spatializationVolumeSmoothTimeInMilliseconds = 0;
		defaultVolumeSmoothTimeInFrames = 0;
		preMixStackSizeInBytes = 0;
		noAutoStart = false;
		noDevice = false;
		noClip = false;
	}
}
#end

package lime.media;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
#end

/**
	The `AudioFilter` interface represents a filter that can be chained into an `AudioSource`.
**/
interface AudioFilter
{
	#if lime_miniaudio
	/**
		The node that receives audio from the previous filter or the sound.
	**/
	public var inputNode(get, never):MANode;

	/**
		The node that sends audio to the next filter or the engine endpoint.
	**/
	public var outputNode(get, never):MANode;
	#end

	/**
		Releases any resources used by this `AudioFilter`.
	**/
	public function dispose():Void;
}

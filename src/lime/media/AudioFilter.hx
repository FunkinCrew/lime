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
		The underlying `MANode` of this filter, which is used to connect it to other nodes in the `AudioSource`.
	**/
	public var node(get, never):MANode;
	#end

	/**
		Releases any resources used by this `AudioFilter`.
	**/
	public function dispose():Void;
}

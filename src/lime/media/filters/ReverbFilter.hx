package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MAReverbNodeConfig;
import lime.media.miniaudio.nodes.MAReverbNode;
#end

/**
	The `ReverbFilter` class adds reverb to a sound, making it sound like it is in a room.
**/
class ReverbFilter implements AudioFilter
{
	/**
		The size of the room, from `0` to `1`. Larger rooms give longer reverb.
	**/
	public var roomSize(get, set):Float;

	/**
		How much the high frequencies fade out in the reverb, from `0` to `1`. Higher values sound darker.
	**/
	public var damping(get, set):Float;

	/**
		The stereo width of the reverb, from `0` to `1`.
	**/
	public var width(get, set):Float;

	/**
		The volume of the reverb, from `0` to `1`.
	**/
	public var wetVolume(get, set):Float;

	/**
		The volume of the original sound, from `0` to `1`. `0.5` is the original volume.
	**/
	public var dryVolume(get, set):Float;

	/**
		The mode of the reverb. Values below `0.5` are normal, values above `0.5` are frozen. A frozen reverb holds its current sound and never fades out. It reads back as `0` or `1`.
	**/
	public var mode(get, set):Float;

	#if lime_miniaudio
	/**
		The node that receives audio from the previous filter or the sound.
	**/
	public var inputNode(get, never):MANode;

	/**
		The node that sends audio to the next filter or the engine endpoint.
	**/
	public var outputNode(get, never):MANode;

	@:noCompletion private var __reverbNodeConfig:MAReverbNodeConfig;
	@:noCompletion private var __reverbNode:MAReverbNode;
	#end

	/**
		Creates a new `ReverbFilter` instance.
	**/
	public function new():Void
	{
		#if lime_miniaudio
		__reverbNodeConfig = MAReverbNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate());

		__reverbNode = MAReverbNode.init(AudioManager.engine.get_node_graph(), __reverbNodeConfig);
		#end
	}

	/**
		Releases any resources used by this `ReverbFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__reverbNode != null)
		{
			__reverbNode.uninit();
			__reverbNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __reverbNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __reverbNode;
	}
	#end

	@:noCompletion private function get_roomSize():Float
	{
		#if lime_miniaudio
		return __reverbNode != null ? __reverbNode.get_room_size() : __reverbNodeConfig.roomSize;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_roomSize(value:Float):Float
	{
		#if lime_miniaudio
		__reverbNodeConfig.roomSize = value;

		if (__reverbNode != null)
		{
			__reverbNode.set_room_size(value);
		}
		#end

		return value;
	}

	@:noCompletion private function get_damping():Float
	{
		#if lime_miniaudio
		return __reverbNode != null ? __reverbNode.get_damping() : __reverbNodeConfig.damping;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_damping(value:Float):Float
	{
		#if lime_miniaudio
		__reverbNodeConfig.damping = value;

		if (__reverbNode != null)
		{
			__reverbNode.set_damping(value);
		}
		#end

		return value;
	}

	@:noCompletion private function get_width():Float
	{
		#if lime_miniaudio
		return __reverbNode != null ? __reverbNode.get_width() : __reverbNodeConfig.width;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_width(value:Float):Float
	{
		#if lime_miniaudio
		__reverbNodeConfig.width = value;

		if (__reverbNode != null)
		{
			__reverbNode.set_width(value);
		}
		#end

		return value;
	}

	@:noCompletion private function get_wetVolume():Float
	{
		#if lime_miniaudio
		return __reverbNode != null ? __reverbNode.get_wet() : __reverbNodeConfig.wetVolume;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_wetVolume(value:Float):Float
	{
		#if lime_miniaudio
		__reverbNodeConfig.wetVolume = value;

		if (__reverbNode != null)
		{
			__reverbNode.set_wet(value);
		}
		#end

		return value;
	}

	@:noCompletion private function get_dryVolume():Float
	{
		#if lime_miniaudio
		return __reverbNode != null ? __reverbNode.get_dry() : __reverbNodeConfig.dryVolume;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_dryVolume(value:Float):Float
	{
		#if lime_miniaudio
		__reverbNodeConfig.dryVolume = value;

		if (__reverbNode != null)
		{
			__reverbNode.set_dry(value);
		}
		#end

		return value;
	}

	@:noCompletion private function get_mode():Float
	{
		#if lime_miniaudio
		return __reverbNode != null ? __reverbNode.get_mode() : __reverbNodeConfig.mode;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_mode(value:Float):Float
	{
		#if lime_miniaudio
		__reverbNodeConfig.mode = value;

		if (__reverbNode != null)
		{
			__reverbNode.set_mode(value);
		}
		#end

		return value;
	}
}

package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MANotchNodeConfig;
import lime.media.miniaudio.nodes.MANotchNode;
#end

/**
	The `NotchFilter` class removes a narrow band of frequencies from a sound and lets the rest through.
**/
class NotchFilter implements AudioFilter
{
	/**
		The center frequency, in Hz, of the band that is removed.

		Must be above `0` and below half of the engine sample rate.
	**/
	public var frequency(get, set):Float;

	/**
		How narrow the removed band is. Higher values are narrower. Must be above `0`.
	**/
	public var q(get, set):Float;

	#if lime_miniaudio
	/**
		The node that receives audio from the previous filter or the sound.
	**/
	public var inputNode(get, never):MANode;

	/**
		The node that sends audio to the next filter or the engine endpoint.
	**/
	public var outputNode(get, never):MANode;

	@:noCompletion private var __notchNodeConfig:MANotchNodeConfig;
	@:noCompletion private var __notchNode:MANotchNode;
	#end

	/**
		Creates a new `NotchFilter` instance.

		@param frequency The center frequency, in Hz, of the band that is removed.
		@param q How narrow the removed band is.
	**/
	public function new(frequency:Float, q:Float = 1):Void
	{
		#if lime_miniaudio
		__notchNodeConfig = MANotchNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate(), q, frequency);

		__notchNode = MANotchNode.init(AudioManager.engine.get_node_graph(), __notchNodeConfig);
		#end
	}

	/**
		Applies the current properties to the filter.

		@return `true` if the filter was updated, `false` otherwise.
	**/
	public function reinit():Bool
	{
		#if lime_miniaudio
		return __notchNode != null && __notchNode.reinit(__notchNodeConfig) == SUCCESS;
		#else
		return false;
		#end
	}

	/**
		Releases any resources used by this `NotchFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__notchNode != null)
		{
			__notchNode.uninit();
			__notchNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __notchNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __notchNode;
	}
	#end

	@:noCompletion private function get_frequency():Float
	{
		#if lime_miniaudio
		return __notchNodeConfig.frequency;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_frequency(value:Float):Float
	{
		#if lime_miniaudio
		return __notchNodeConfig.frequency = value;
		#else
		return value;
		#end
	}

	@:noCompletion private function get_q():Float
	{
		#if lime_miniaudio
		return __notchNodeConfig.q;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_q(value:Float):Float
	{
		#if lime_miniaudio
		return __notchNodeConfig.q = value;
		#else
		return value;
		#end
	}
}

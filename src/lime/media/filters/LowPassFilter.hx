package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MALpfNodeConfig;
import lime.media.miniaudio.nodes.MALpfNode;
#end

/**
	The `LowPassFilter` class attenuates audio frequencies above a cutoff frequency, letting lower frequencies through.
**/
class LowPassFilter implements AudioFilter
{
	/**
		The cutoff frequency of the filter, in Hz. Must be above `0` and below half of the engine sample rate.
	**/
	public var cutoffFrequency(get, set):Float;

	#if lime_miniaudio
	/**
		The node that receives audio from the previous filter or the sound.
	**/
	public var inputNode(get, never):MANode;

	/**
		The node that sends audio to the next filter or the engine endpoint.
	**/
	public var outputNode(get, never):MANode;

	@:noCompletion private var __lpfNodeConfig:MALpfNodeConfig;
	@:noCompletion private var __lpfNode:MALpfNode;
	#end

	/**
		Creates a new `LowPassFilter` instance.

		@param cutoffFrequency The cutoff frequency of the filter, in Hz.
		@param order The steepness of the cutoff, from `1` to `8`.
	**/
	public function new(cutoffFrequency:Float, order:Int = 1):Void
	{
		#if lime_miniaudio
		__lpfNodeConfig = MALpfNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate(), cutoffFrequency,
			Std.int(Math.max(1, Math.min(order, 8))));

		__lpfNode = MALpfNode.init(AudioManager.engine.get_node_graph(), __lpfNodeConfig);
		#end
	}

	/**
		Applies the current properties to the filter.

		@return `true` if the filter was updated, `false` otherwise.
	**/
	public function reinit():Bool
	{
		#if lime_miniaudio
		return __lpfNode != null && __lpfNode.reinit(__lpfNodeConfig) == SUCCESS;
		#else
		return false;
		#end
	}

	/**
		Releases any resources used by this `LowPassFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__lpfNode != null)
		{
			__lpfNode.uninit();
			__lpfNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __lpfNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __lpfNode;
	}
	#end

	@:noCompletion private function get_cutoffFrequency():Float
	{
		#if lime_miniaudio
		return __lpfNodeConfig.cutoffFrequency;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_cutoffFrequency(value:Float):Float
	{
		#if lime_miniaudio
		return __lpfNodeConfig.cutoffFrequency = value;
		#else
		return value;
		#end
	}
}

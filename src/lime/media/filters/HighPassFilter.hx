package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MAHpfNodeConfig;
import lime.media.miniaudio.nodes.MAHpfNode;
#end

/**
	The `HighPassFilter` class attenuates audio frequencies below a cutoff frequency, letting higher frequencies through.
**/
class HighPassFilter implements AudioFilter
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

	@:noCompletion private var __hpfNodeConfig:MAHpfNodeConfig;
	@:noCompletion private var __hpfNode:MAHpfNode;
	#end

	/**
		Creates a new `HighPassFilter` instance.

		@param cutoffFrequency The cutoff frequency of the filter, in Hz.
		@param order The steepness of the cutoff, from `1` to `8`.
	**/
	public function new(cutoffFrequency:Float, order:Int = 1):Void
	{
		#if lime_miniaudio
		final order:Int = Std.int(Math.max(1, Math.min(order, 8)));

		__hpfNodeConfig = MAHpfNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate(), cutoffFrequency, order);

		__hpfNode = MAHpfNode.init(AudioManager.engine.get_node_graph(), __hpfNodeConfig);
		#end
	}

	/**
		Applies the current properties to the filter.

		@return `true` if the filter was updated, `false` otherwise.
	**/
	public function reinit():Bool
	{
		#if lime_miniaudio
		return __hpfNode != null && __hpfNode.reinit(__hpfNodeConfig) == SUCCESS;
		#else
		return false;
		#end
	}

	/**
		Releases any resources used by this `HighPassFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__hpfNode != null)
		{
			__hpfNode.uninit();
			__hpfNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __hpfNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __hpfNode;
	}
	#end

	@:noCompletion private function get_cutoffFrequency():Float
	{
		#if lime_miniaudio
		return __hpfNodeConfig.cutoffFrequency;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_cutoffFrequency(value:Float):Float
	{
		#if lime_miniaudio
		return __hpfNodeConfig.cutoffFrequency = value;
		#else
		return value;
		#end
	}
}

package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MABpfNodeConfig;
import lime.media.miniaudio.nodes.MABpfNode;
#end

/**
	The `BandPassFilter` class lets frequencies around a center frequency through, and attenuates those above and below it.
**/
class BandPassFilter implements AudioFilter
{
	/**
		The center frequency of the band, in Hz. Must be above `0` and below half of the engine sample rate.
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

	@:noCompletion private var __bpfNodeConfig:MABpfNodeConfig;
	@:noCompletion private var __bpfNode:MABpfNode;
	#end

	/**
		Creates a new `BandPassFilter` instance.

		@param cutoffFrequency The center frequency of the band, in Hz.
		@param order The steepness of the band edges, an even number from `2` to `8`. Higher values give a narrower band.
	**/
	public function new(cutoffFrequency:Float, order:Int = 2):Void
	{
		#if lime_miniaudio
		final clampedOrder:Int = Std.int(Math.max(2, Math.min(order, 8)));

		__bpfNodeConfig = MABpfNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate(), cutoffFrequency,
			clampedOrder - clampedOrder % 2);

		__bpfNode = MABpfNode.init(AudioManager.engine.get_node_graph(), __bpfNodeConfig);
		#end
	}

	/**
		Applies the current properties to the filter.

		@return `true` if the filter was updated, `false` otherwise.
	**/
	public function reinit():Bool
	{
		#if lime_miniaudio
		return __bpfNode != null && __bpfNode.reinit(__bpfNodeConfig) == SUCCESS;
		#else
		return false;
		#end
	}

	/**
		Releases any resources used by this `BandPassFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__bpfNode != null)
		{
			__bpfNode.uninit();
			__bpfNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __bpfNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __bpfNode;
	}
	#end

	@:noCompletion private function get_cutoffFrequency():Float
	{
		#if lime_miniaudio
		return __bpfNodeConfig.cutoffFrequency;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_cutoffFrequency(value:Float):Float
	{
		#if lime_miniaudio
		return __bpfNodeConfig.cutoffFrequency = value;
		#else
		return value;
		#end
	}
}

package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MAPeakNodeConfig;
import lime.media.miniaudio.nodes.MAPeakNode;
#end

/**
	The `PeakFilter` class boosts or cuts a band of frequencies around a center frequency.
**/
class PeakFilter implements AudioFilter
{
	/**
		The center frequency, in Hz, of the band that is boosted or cut. Must be above `0` and below half of the engine sample rate.
	**/
	public var frequency(get, set):Float;

	/**
		The amount to boost or cut, in decibels. Positive values boost, negative values cut.
	**/
	public var gainDB(get, set):Float;

	/**
		How narrow the band is. Higher values are narrower. Must be above `0`.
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

	@:noCompletion private var __peakNodeConfig:MAPeakNodeConfig;
	@:noCompletion private var __peakNode:MAPeakNode;
	#end

	/**
		Creates a new `PeakFilter` instance.

		@param frequency The center frequency, in Hz, of the band that is boosted or cut.
		@param gainDB The amount to boost or cut, in decibels.
		@param q How narrow the band is.
	**/
	public function new(frequency:Float, gainDB:Float, q:Float = 1):Void
	{
		#if lime_miniaudio
		__peakNodeConfig = MAPeakNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate(), gainDB, q, frequency);

		__peakNode = MAPeakNode.init(AudioManager.engine.get_node_graph(), __peakNodeConfig);
		#end
	}

	/**
		Applies the current properties to the filter.

		@return `true` if the filter was updated, `false` otherwise.
	**/
	public function reinit():Bool
	{
		#if lime_miniaudio
		return __peakNode != null && __peakNode.reinit(__peakNodeConfig) == SUCCESS;
		#else
		return false;
		#end
	}

	/**
		Releases any resources used by this `PeakFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__peakNode != null)
		{
			__peakNode.uninit();
			__peakNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __peakNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __peakNode;
	}
	#end

	@:noCompletion private function get_frequency():Float
	{
		#if lime_miniaudio
		return __peakNodeConfig.frequency;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_frequency(value:Float):Float
	{
		#if lime_miniaudio
		return __peakNodeConfig.frequency = value;
		#else
		return value;
		#end
	}

	@:noCompletion private function get_gainDB():Float
	{
		#if lime_miniaudio
		return __peakNodeConfig.gainDB;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_gainDB(value:Float):Float
	{
		#if lime_miniaudio
		return __peakNodeConfig.gainDB = value;
		#else
		return value;
		#end
	}

	@:noCompletion private function get_q():Float
	{
		#if lime_miniaudio
		return __peakNodeConfig.q;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_q(value:Float):Float
	{
		#if lime_miniaudio
		return __peakNodeConfig.q = value;
		#else
		return value;
		#end
	}
}

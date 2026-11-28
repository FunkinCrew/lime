package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MALoshelfNodeConfig;
import lime.media.miniaudio.nodes.MALoshelfNode;
#end

/**
	The `LowShelfFilter` class boosts or cuts the low frequencies of a sound.
**/
class LowShelfFilter implements AudioFilter
{
	/**
		The frequency, in Hz, around which the low frequencies are boosted or cut.

		Must be above `0` and below half of the engine sample rate.
	**/
	public var frequency(get, set):Float;

	/**
		The amount to boost or cut, in decibels. Positive values boost, negative values cut.
	**/
	public var gainDB(get, set):Float;

	/**
		How sharp the change is. Higher values are sharper. `1` is a good default.
	**/
	public var shelfSlope(get, set):Float;

	#if lime_miniaudio
	/**
		The underlying `MANode` of this filter, which is used to connect it to other nodes in the audio graph.
	**/
	public var node(get, never):MANode;

	@:noCompletion private var __loshelfNodeConfig:MALoshelfNodeConfig;
	@:noCompletion private var __loshelfNode:MALoshelfNode;
	#end

	/**
		Creates a new `LowShelfFilter` instance.

		@param frequency The frequency, in Hz, around which the low frequencies are boosted or cut.
		@param gainDB The amount to boost or cut, in decibels.
		@param shelfSlope How sharp the change is.
	**/
	public function new(frequency:Float, gainDB:Float, shelfSlope:Float = 1):Void
	{
		#if lime_miniaudio
		__loshelfNodeConfig = MALoshelfNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate(), gainDB, shelfSlope,
			frequency);

		__loshelfNode = MALoshelfNode.init(AudioManager.engine.get_node_graph(), __loshelfNodeConfig);
		#end
	}

	/**
		Applies the current properties to the filter.

		@return `true` if the filter was updated, `false` otherwise.
	**/
	public function reinit():Bool
	{
		#if lime_miniaudio
		return __loshelfNode != null && __loshelfNode.reinit(__loshelfNodeConfig) == SUCCESS;
		#else
		return false;
		#end
	}

	/**
		Releases any resources used by this `LowShelfFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__loshelfNode != null)
		{
			__loshelfNode.uninit();
			__loshelfNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_node():MANode
	{
		return __loshelfNode;
	}
	#end

	@:noCompletion private function get_frequency():Float
	{
		#if lime_miniaudio
		return __loshelfNodeConfig.frequency;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_frequency(value:Float):Float
	{
		#if lime_miniaudio
		return __loshelfNodeConfig.frequency = value;
		#else
		return value;
		#end
	}

	@:noCompletion private function get_gainDB():Float
	{
		#if lime_miniaudio
		return __loshelfNodeConfig.gainDB;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_gainDB(value:Float):Float
	{
		#if lime_miniaudio
		return __loshelfNodeConfig.gainDB = value;
		#else
		return value;
		#end
	}

	@:noCompletion private function get_shelfSlope():Float
	{
		#if lime_miniaudio
		return __loshelfNodeConfig.shelfSlope;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_shelfSlope(value:Float):Float
	{
		#if lime_miniaudio
		return __loshelfNodeConfig.shelfSlope = value;
		#else
		return value;
		#end
	}
}

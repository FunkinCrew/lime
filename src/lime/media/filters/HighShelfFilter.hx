package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MAHishelfNodeConfig;
import lime.media.miniaudio.nodes.MAHishelfNode;
#end

/**
	The `HighShelfFilter` class boosts or cuts the high frequencies of a sound.
**/
class HighShelfFilter implements AudioFilter
{
	/**
		The frequency, in Hz, around which the high frequencies are boosted or cut. Must be above `0` and below half of the engine sample rate.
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
		The node that receives audio from the previous filter or the sound.
	**/
	public var inputNode(get, never):MANode;

	/**
		The node that sends audio to the next filter or the engine endpoint.
	**/
	public var outputNode(get, never):MANode;

	@:noCompletion private var __hishelfNodeConfig:MAHishelfNodeConfig;
	@:noCompletion private var __hishelfNode:MAHishelfNode;
	#end

	/**
		Creates a new `HighShelfFilter` instance.

		@param frequency The frequency, in Hz, around which the high frequencies are boosted or cut.
		@param gainDB The amount to boost or cut, in decibels.
		@param shelfSlope How sharp the change is.
	**/
	public function new(frequency:Float, gainDB:Float, shelfSlope:Float = 1):Void
	{
		#if lime_miniaudio
		__hishelfNodeConfig = MAHishelfNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate(), gainDB, shelfSlope,
			frequency);

		__hishelfNode = MAHishelfNode.init(AudioManager.engine.get_node_graph(), __hishelfNodeConfig);
		#end
	}

	/**
		Applies the current properties to the filter.

		@return `true` if the filter was updated, `false` otherwise.
	**/
	public function reinit():Bool
	{
		#if lime_miniaudio
		return __hishelfNode != null && __hishelfNode.reinit(__hishelfNodeConfig) == SUCCESS;
		#else
		return false;
		#end
	}

	/**
		Releases any resources used by this `HighShelfFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__hishelfNode != null)
		{
			__hishelfNode.uninit();
			__hishelfNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __hishelfNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __hishelfNode;
	}
	#end

	@:noCompletion private function get_frequency():Float
	{
		#if lime_miniaudio
		return __hishelfNodeConfig.frequency;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_frequency(value:Float):Float
	{
		#if lime_miniaudio
		return __hishelfNodeConfig.frequency = value;
		#else
		return value;
		#end
	}

	@:noCompletion private function get_gainDB():Float
	{
		#if lime_miniaudio
		return __hishelfNodeConfig.gainDB;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_gainDB(value:Float):Float
	{
		#if lime_miniaudio
		return __hishelfNodeConfig.gainDB = value;
		#else
		return value;
		#end
	}

	@:noCompletion private function get_shelfSlope():Float
	{
		#if lime_miniaudio
		return __hishelfNodeConfig.shelfSlope;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_shelfSlope(value:Float):Float
	{
		#if lime_miniaudio
		return __hishelfNodeConfig.shelfSlope = value;
		#else
		return value;
		#end
	}
}

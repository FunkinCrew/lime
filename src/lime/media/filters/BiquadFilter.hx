package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MABiquadNodeConfig;
import lime.media.miniaudio.nodes.MABiquadNode;
#end

/**
	The `BiquadFilter` class applies a filter defined by its coefficients.
**/
class BiquadFilter implements AudioFilter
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

	@:noCompletion private var __biquadNodeConfig:MABiquadNodeConfig;
	@:noCompletion private var __biquadNode:MABiquadNode;
	#end

	/**
		Creates a new `BiquadFilter` instance.

		The default coefficients leave the audio unchanged.

		@param b0 Multiplies the current input sample.
		@param b1 Multiplies the input sample from one step ago.
		@param b2 Multiplies the input sample from two steps ago.
		@param a0 Scales the result. Must not be `0`, and is usually `1`.
		@param a1 Feeds back the output sample from one step ago.
		@param a2 Feeds back the output sample from two steps ago.
	**/
	public function new(b0:Float = 1, b1:Float = 0, b2:Float = 0, a0:Float = 1, a1:Float = 0, a2:Float = 0):Void
	{
		#if lime_miniaudio
		__biquadNodeConfig = MABiquadNodeConfig.init(AudioManager.engine.get_channels(), b0, b1, b2, a0, a1, a2);

		__biquadNode = MABiquadNode.init(AudioManager.engine.get_node_graph(), __biquadNodeConfig);
		#end
	}

	/**
		Sets the coefficients of the filter. `a0` must not be `0`.

		Bad values can make the audio very loud.
	**/
	public function setCoefficients(b0:Float, b1:Float, b2:Float, a0:Float, a1:Float, a2:Float):Void
	{
		#if lime_miniaudio
		__biquadNodeConfig.b0 = b0;
		__biquadNodeConfig.b1 = b1;
		__biquadNodeConfig.b2 = b2;
		__biquadNodeConfig.a0 = a0;
		__biquadNodeConfig.a1 = a1;
		__biquadNodeConfig.a2 = a2;
		#end
	}

	/**
		Applies the current coefficients to the filter.

		@return `true` if the filter was updated, `false` otherwise.
	**/
	public function reinit():Bool
	{
		#if lime_miniaudio
		return __biquadNode != null && __biquadNode.reinit(__biquadNodeConfig) == SUCCESS;
		#else
		return false;
		#end
	}

	/**
		Releases any resources used by this `BiquadFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__biquadNode != null)
		{
			__biquadNode.uninit();
			__biquadNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __biquadNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __biquadNode;
	}
	#end
}

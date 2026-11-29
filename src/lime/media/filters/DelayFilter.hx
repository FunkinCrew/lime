package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MADelayNodeConfig;
import lime.media.miniaudio.nodes.MADelayNode;
#end

/**
	The `DelayFilter` class adds echoes to a sound.
**/
class DelayFilter implements AudioFilter
{
	/**
		How loud each echo is compared to the one before it. Lower values fade out faster. Keep it below `1`, or the echoes never fade out.
	**/
	public var decay(get, set):Float;

	#if lime_miniaudio
	/**
		The node that receives audio from the previous filter or the sound.
	**/
	public var inputNode(get, never):MANode;

	/**
		The node that sends audio to the next filter or the engine endpoint.
	**/
	public var outputNode(get, never):MANode;

	@:noCompletion private var __delayNodeConfig:MADelayNodeConfig;
	@:noCompletion private var __delayNode:MADelayNode;
	#end

	/**
		Creates a new `DelayFilter` instance.

		@param delayInFrames The time between echoes, in frames.
		@param decay How loud each echo is compared to the one before it.
	**/
	public function new(delayInFrames:Int, decay:Float = 0.5):Void
	{
		#if lime_miniaudio
		final delayInFrames:Int = Std.int(Math.max(1, delayInFrames));

		__delayNodeConfig = MADelayNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate(), delayInFrames, decay);

		__delayNode = MADelayNode.init(AudioManager.engine.get_node_graph(), __delayNodeConfig);
		#end
	}

	/**
		Releases any resources used by this `DelayFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__delayNode != null)
		{
			__delayNode.uninit();
			__delayNode = null;
		}
		#end
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __delayNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __delayNode;
	}
	#end

	@:noCompletion private function get_decay():Float
	{
		#if lime_miniaudio
		return __delayNode != null ? __delayNode.get_decay() : __delayNodeConfig.decay;
		#else
		return 0;
		#end
	}

	@:noCompletion private function set_decay(value:Float):Float
	{
		#if lime_miniaudio
		__delayNodeConfig.decay = value;

		if (__delayNode != null)
		{
			__delayNode.set_decay(value);
		}
		#end

		return value;
	}
}

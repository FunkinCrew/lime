package lime.media.filters.bridge;

#if lime_miniaudio
#if cpp
import cpp.Pointer;
import cpp.UInt8;
#end

import haxe.atomic.AtomicBool;

import lime.media.miniaudio.MAAudioRingBuffer;
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.nodes.MABridgeNode;
import lime.media.miniaudio.nodes.MABridgeNodeConfig;
import lime.utils.Float32Array;

import sys.thread.Lock;
import sys.thread.Thread;
#end

/**
	The `BridgeFilter` class lets you process the raw audio frames of a sound with your own code on a worker thread.
**/
class BridgeFilter implements AudioFilter
{
	/**
		How many frames the buffer holds and how many are read from the input ring buffer per pass.
	**/
	@:noCompletion private static inline final FRAME_COUNT:Int = 512;

	#if lime_miniaudio
	/**
		The node that receives audio from the previous filter or the sound.
	**/
	public var inputNode(get, never):MANode;

	/**
		The node that sends audio to the next filter or the engine endpoint.
	**/
	public var outputNode(get, never):MANode;

	@:noCompletion private var __bridgeNodeConfig:MABridgeNodeConfig;
	@:noCompletion private var __bridgeNode:MABridgeNode;
	@:noCompletion private var __processor:BridgeFilterProcessor;
	@:noCompletion private var __inputRingBuffer:MAAudioRingBuffer;
	@:noCompletion private var __outputRingBuffer:MAAudioRingBuffer;
	@:noCompletion private var __buffer:Float32Array;
	@:noCompletion private var __running:AtomicBool;
	@:noCompletion private var __thread:Thread;
	@:noCompletion private var __stopLock:Lock;
	#end

	/**
		Creates a new `BridgeFilter` instance.

		@param processor The `BridgeFilterProcessor` that processes the frames, or `null` to pass the sound through unchanged.
		@param prefillFrames The number of silent frames queued up front, which sets the delay of the filter.
		@param bypassOnUnderrun Whether to play the original sound instead of silence when `processor` falls behind.
	**/
	public function new(?processor:BridgeFilterProcessor, prefillFrames:Int = 1024, bypassOnUnderrun:Bool = false):Void
	{
		#if lime_miniaudio
		__running = new AtomicBool(false);

		__bridgeNodeConfig = MABridgeNodeConfig.init(AudioManager.engine.get_channels(), AudioManager.engine.get_sample_rate());

		__bridgeNodeConfig.prefillFrames = prefillFrames;

		__bridgeNodeConfig.bypassOnUnderrun = bypassOnUnderrun;

		__bridgeNode = MABridgeNode.init(AudioManager.engine.get_node_graph(), __bridgeNodeConfig);

		if (__bridgeNode != null)
		{
			__processor = processor;
			__inputRingBuffer = __bridgeNode.get_input_ring_buffer();
			__outputRingBuffer = __bridgeNode.get_output_ring_buffer();
			__buffer = new Float32Array(FRAME_COUNT * __bridgeNodeConfig.channels);
			__running.store(true);
			__stopLock = new Lock();
			__thread = Thread.create(__process);
		}
		#end
	}

	/**
		Releases any resources used by this `BridgeFilter`.
	**/
	public function dispose():Void
	{
		#if lime_miniaudio
		if (__running.load())
		{
			__running.store(false);

			if (!__stopLock.wait(5.0))
			{
				return;
			}

			__thread = null;
		}

		__processor = null;
		__inputRingBuffer = null;
		__outputRingBuffer = null;

		if (__bridgeNode != null)
		{
			__bridgeNode.uninit();
			__bridgeNode = null;
		}
		#end
	}

	#if lime_miniaudio
	@:noCompletion private function __process():Void
	{
		#if cpp
		final bufferPtr:Pointer<UInt8> = Pointer.ofArray(__buffer.buffer.getData());
		#end
		final channels:Int = __bridgeNodeConfig.channels;
		final sampleRate:Int = __bridgeNodeConfig.sampleRate;

		while (__running.load())
		{
			final frames:Int = __inputRingBuffer.read_pcm_frames(#if cpp bufferPtr #else null #end, FRAME_COUNT);

			if (frames <= 0)
			{
				Sys.sleep(0.001);

				continue;
			}

			if (__processor != null)
			{
				try
				{
					__processor.process(__buffer, frames, channels, sampleRate);
				}
				catch (e:Dynamic) {}
			}

			__outputRingBuffer.write_pcm_frames(#if cpp bufferPtr #else null #end, frames);
		}

		__stopLock.release();
	}
	#end

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return __bridgeNode;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return __bridgeNode;
	}
	#end
}

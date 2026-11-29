package lime._internal.backend.native;

#if cpp
import cpp.Pointer;
#end

import lime.media.AudioFilter;
import lime.media.AudioManager;
import lime.media.AudioSource;
import lime.media.miniaudio.MAAudioBuffer;
import lime.media.miniaudio.MAAudioBufferConfig;
import lime.media.miniaudio.MAAudioRingBuffer;
import lime.media.miniaudio.MANode;
import lime.media.miniaudio.MASound;
import lime.media.miniaudio.MASoundConfig;

@:access(lime.media.AudioBuffer)
class NativeAudioSource
{
	private var filters:Array<AudioFilter> = [];
	private var preRingBuffers:Array<MAAudioRingBuffer> = [];
	private var postRingBuffers:Array<MAAudioRingBuffer> = [];
	private var buffer:MAAudioBuffer;
	private var handle:MASound;
	private var parent:AudioSource;

	public function new(parent:AudioSource):Void
	{
		this.parent = parent;
	}

	public function dispose():Void
	{
		if (handle != null)
		{
			handle.stop();
			handle.uninit();
			handle = null;

			parent.buffer.__audioSources.remove(parent);
		}

		for (filter in filters)
		{
			final outputNode:MANode = filter.outputNode;

			if (outputNode != null)
			{
				outputNode.detach_output_bus(0);
			}
		}

		filters = [];

		if (buffer != null)
		{
			buffer.uninit();
			buffer = null;
		}

		preRingBuffers = [];

		postRingBuffers = [];
	}

	public function init():Void
	{
		if (handle == null)
		{
			if (parent.buffer.__srcMADecoder != null)
			{
				final config:MASoundConfig = MASoundConfig.init();

				config.flags = MASound.FLAG_NO_SPATIALIZATION;
				config.pDataSource = parent.buffer.__srcMADecoder;
				config.pNotifications.onAtEnd = sound_atEnd;

				handle = MASound.init(AudioManager.engine, config);
			}
			else if (parent.buffer.__srcMAAudioBuffer != null)
			{
				final config:MASoundConfig = MASoundConfig.init();

				config.flags = MASound.FLAG_NO_SPATIALIZATION;
				config.pDataSource = parent.buffer.__srcMAAudioBuffer;
				config.pNotifications.onAtEnd = sound_atEnd;

				handle = MASound.init(AudioManager.engine, config);
			}
			else if (parent.buffer.__srcMAAudioRingBuffer != null)
			{
				final config:MASoundConfig = MASoundConfig.init();

				config.flags = MASound.FLAG_NO_SPATIALIZATION;
				config.pDataSource = parent.buffer.__srcMAAudioRingBuffer;
				config.pNotifications.onAtEnd = sound_atEnd;

				handle = MASound.init(AudioManager.engine, config);
			}
			else if (parent.buffer.data != null && parent.buffer.data.length > 0)
			{
				if (buffer == null)
				{
					buffer = MAAudioBuffer.init(MAAudioBufferConfig.init(parent.buffer.format, parent.buffer.channels, parent.buffer.sampleRate,
						parent.buffer.frames, #if cpp Pointer.ofArray(parent.buffer.data.buffer.getData()) #else null #end));
				}

				final config:MASoundConfig = MASoundConfig.init();

				config.flags = MASound.FLAG_NO_SPATIALIZATION;
				config.pDataSource = buffer;
				config.pNotifications.onAtEnd = sound_atEnd;

				handle = MASound.init(AudioManager.engine, config);
			}

			if (handle != null)
			{
				for (ringBuffer in preRingBuffers)
				{
					handle.add_tap(ringBuffer, false);
				}

				for (ringBuffer in postRingBuffers)
				{
					handle.add_tap(ringBuffer, true);
				}

				if (filters.length > 0)
				{
					rebuildFilterChain();
				}

				parent.buffer.__audioSources.push(parent);
			}
		}
	}

	public function play():Void
	{
		if (handle != null)
		{
			handle.start();
		}
	}

	public function pause():Void
	{
		if (handle != null)
		{
			handle.stop();
		}
	}

	public function stop():Void
	{
		if (handle != null)
		{
			handle.stop();

			handle.seek_to_pcm_frame(0);
		}
	}

	public function addFilter(filter:AudioFilter):Bool
	{
		if (filter == null)
		{
			return false;
		}

		if (!filters.contains(filter))
		{
			filters.push(filter);

			if (!rebuildFilterChain())
			{
				filters.remove(filter);

				rebuildFilterChain();

				return false;
			}
		}

		return true;
	}

	public function removeFilter(filter:AudioFilter):Void
	{
		if (filter != null && filters.remove(filter))
		{
			rebuildFilterChain();

			final outputNode:MANode = filter.outputNode;

			if (outputNode != null)
			{
				outputNode.detach_output_bus(0);
			}
		}
	}

	public function addPreRingBuffer(rb:MAAudioRingBuffer):Bool
	{
		if (preRingBuffers.contains(rb))
			return true;

		if (handle != null && !handle.add_tap(rb, false))
			return false;

		preRingBuffers.push(rb);

		return true;
	}

	public function removePreRingBuffer(rb:MAAudioRingBuffer):Void
	{
		if (preRingBuffers.remove(rb))
		{
			if (handle != null)
			{
				handle.remove_tap(rb, false);
			}
		}
	}

	public function addPostRingBuffer(rb:MAAudioRingBuffer):Bool
	{
		if (postRingBuffers.contains(rb))
			return true;

		if (handle != null && !handle.add_tap(rb, true))
			return false;

		postRingBuffers.push(rb);

		return true;
	}

	public function removePostRingBuffer(rb:MAAudioRingBuffer):Void
	{
		if (postRingBuffers.remove(rb))
		{
			if (handle != null)
			{
				handle.remove_tap(rb, true);
			}
		}
	}

	private function rebuildFilterChain():Bool
	{
		if (handle != null)
		{
			final endpoint:MANode = AudioManager.engine.get_endpoint();

			if (endpoint == null)
			{
				return false;
			}

			final active:Array<AudioFilter> = [];

			for (filter in filters)
			{
				if (filter != null && filter.inputNode != null && filter.outputNode != null && !active.contains(filter))
				{
					active.push(filter);
				}
			}

			final sources:Array<MANode> = [handle];
			final targets:Array<MANode> = [];

			for (filter in active)
			{
				targets.push(filter.inputNode);
				sources.push(filter.outputNode);
			}

			targets.push(endpoint);

			for (source in sources)
			{
				source.detach_output_bus(0);
			}

			for (i in 0...sources.length)
			{
				if (sources[i].attach_output_bus(0, targets[i], 0) != SUCCESS)
				{
					for (j in 0...i)
					{
						sources[j].detach_output_bus(0);
					}

					return false;
				}
			}
		}

		return true;
	}

	// Event Handlers

	private function sound_atEnd():Void
	{
		parent.onComplete.dispatch();
	}

	// Get & Set Methods
	public function getLength():Float
	{
		return handle != null ? handle.get_length_in_seconds() * 1000.0 : 0;
	}

	public function getCurrentTime():Float
	{
		return handle != null ? cast handle.get_cursor_in_seconds() * 1000.0 : 0;
	}

	public function setCurrentTime(value:Float):Float
	{
		if (handle != null)
		{
			handle.seek_to_second(value / 1000.0);
		}

		return value;
	}

	public function getGain():Float
	{
		return handle != null ? handle.get_volume() : 1;
	}

	public function setGain(value:Float):Float
	{
		if (handle != null)
		{
			handle.set_volume(value);
		}

		return value;
	}

	public function getPitch():Float
	{
		return handle != null ? handle.get_pitch() : 1;
	}

	public function setPitch(value:Float):Float
	{
		if (handle != null)
		{
			handle.set_pitch(value);
		}

		return value;
	}

	public function getPan():Float
	{
		return handle != null ? handle.get_pan() : 0;
	}

	public function setPan(value:Float):Float
	{
		if (handle != null)
		{
			handle.set_pan(value);
		}

		return value;
	}

	public function getLoop():Bool
	{
		return handle != null ? handle.is_looping() : false;
	}

	public function setLoop(value:Bool):Bool
	{
		if (handle != null)
		{
			handle.set_looping(value);
		}

		return value;
	}

	public function getPlaying():Bool
	{
		return handle != null ? handle.is_playing() : false;
	}
}

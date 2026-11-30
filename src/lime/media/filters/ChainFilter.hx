package lime.media.filters;

#if lime_miniaudio
import lime.media.miniaudio.MANode;
#end

/**
	The `ChainFilter` class joins several `AudioFilter`s in order and acts as a single `AudioFilter`.
**/
class ChainFilter implements AudioFilter
{
	/**
		The filters in this chain, in processing order.
	**/
	public var filters(default, null):Array<AudioFilter> = [];

	#if lime_miniaudio
	/**
		The node that receives audio from the previous filter or the sound.
	**/
	public var inputNode(get, never):MANode;

	/**
		The node that sends audio to the next filter or the engine endpoint.
	**/
	public var outputNode(get, never):MANode;
	#end

	/**
		Creates a new `ChainFilter` instance.
	**/
	public function new():Void {}

	/**
		Appends a filter to the end of the chain, which should be done before the chain is added to an `AudioSource`.
	**/
	public function add(filter:AudioFilter):AudioFilter
	{
		if (filter == null || filters.contains(filter))
		{
			return null;
		}

		#if lime_miniaudio
		if (filter.inputNode == null || filter.outputNode == null)
		{
			return null;
		}

		if (filters.length > 0)
		{
			final previous:MANode = filters[filters.length - 1].outputNode;

			if (previous == null || previous.attach_output_bus(0, filter.inputNode, 0) != SUCCESS)
			{
				return null;
			}
		}
		#end

		filters.push(filter);

		return filter;
	}

	/**
		Releases any resources used by this `ChainFilter` and every filter in it.
	**/
	public function dispose():Void
	{
		for (filter in filters)
		{
			filter.dispose();
		}

		filters = [];
	}

	// Get & Set Methods
	#if lime_miniaudio
	@:noCompletion private function get_inputNode():MANode
	{
		return filters.length > 0 ? filters[0].inputNode : null;
	}

	@:noCompletion private function get_outputNode():MANode
	{
		return filters.length > 0 ? filters[filters.length - 1].outputNode : null;
	}
	#end
}

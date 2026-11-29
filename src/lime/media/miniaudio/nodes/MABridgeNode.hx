package lime.media.miniaudio.nodes;

#if (!lime_doc_gen || lime_miniaudio)
import lime._internal.backend.native.NativeCFFI;
import lime.media.miniaudio.MAAudioRingBuffer;

@:access(lime._internal.backend.native.NativeCFFI)
@:forward
abstract MABridgeNode(MANode) from MANode to MANode
{
	public static function init(pNodeGraph:MANodeGraph, pConfig:MABridgeNodeConfig):MABridgeNode
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		if (pConfig != null)
		{
			return NativeCFFI.lime_ma_bridge_node_init(pNodeGraph, pConfig.toDynamicObject());
		}
		#end

		return null;
	}

	public function uninit():Void
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		NativeCFFI.lime_ma_bridge_node_uninit(this);
		#end
	}

	public function get_input_ring_buffer():MAAudioRingBuffer
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		return NativeCFFI.lime_ma_bridge_node_get_input_ring_buffer(this);
		#else
		return null;
		#end
	}

	public function get_output_ring_buffer():MAAudioRingBuffer
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		return NativeCFFI.lime_ma_bridge_node_get_output_ring_buffer(this);
		#else
		return null;
		#end
	}

	@:noCompletion @:op(A == B) private static inline function equalsPointer(a:MABridgeNode, b:MABridgeNode):Bool
	{
		return a.get() == b.get();
	}

	@:noCompletion @:op(A != B) private static inline function notEqualsPointer(a:MABridgeNode, b:MABridgeNode):Bool
	{
		return a.get() != b.get();
	}
}
#end

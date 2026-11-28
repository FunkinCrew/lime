package lime.media.miniaudio.nodes;

#if (!lime_doc_gen || lime_miniaudio)
import lime._internal.backend.native.NativeCFFI;

@:access(lime._internal.backend.native.NativeCFFI)
@:forward
abstract MAReverbNode(MANode) from MANode to MANode
{
	public static function init(pNodeGraph:MANodeGraph, pConfig:MAReverbNodeConfig):MAReverbNode
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		if (pConfig != null)
		{
			return NativeCFFI.lime_ma_reverb_node_init(pNodeGraph, pConfig.toDynamicObject());
		}
		#end

		return null;
	}

	public function uninit():Void
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		NativeCFFI.lime_ma_reverb_node_uninit(this);
		#end
	}

	public function set_room_size(value:Float):Void
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		NativeCFFI.lime_ma_reverb_node_set_room_size(this, value);
		#end
	}

	public function get_room_size():Float
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		return NativeCFFI.lime_ma_reverb_node_get_room_size(this);
		#else
		return 0.0;
		#end
	}

	public function set_damping(value:Float):Void
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		NativeCFFI.lime_ma_reverb_node_set_damping(this, value);
		#end
	}

	public function get_damping():Float
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		return NativeCFFI.lime_ma_reverb_node_get_damping(this);
		#else
		return 0.0;
		#end
	}

	public function set_width(value:Float):Void
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		NativeCFFI.lime_ma_reverb_node_set_width(this, value);
		#end
	}

	public function get_width():Float
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		return NativeCFFI.lime_ma_reverb_node_get_width(this);
		#else
		return 0.0;
		#end
	}

	public function set_wet(value:Float):Void
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		NativeCFFI.lime_ma_reverb_node_set_wet(this, value);
		#end
	}

	public function get_wet():Float
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		return NativeCFFI.lime_ma_reverb_node_get_wet(this);
		#else
		return 0.0;
		#end
	}

	public function set_dry(value:Float):Void
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		NativeCFFI.lime_ma_reverb_node_set_dry(this, value);
		#end
	}

	public function get_dry():Float
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		return NativeCFFI.lime_ma_reverb_node_get_dry(this);
		#else
		return 0.0;
		#end
	}

	public function set_mode(value:Float):Void
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		NativeCFFI.lime_ma_reverb_node_set_mode(this, value);
		#end
	}

	public function get_mode():Float
	{
		#if (lime_cffi && lime_miniaudio && !macro)
		return NativeCFFI.lime_ma_reverb_node_get_mode(this);
		#else
		return 0.0;
		#end
	}

	@:noCompletion @:op(A == B) private static inline function equalsPointer(a:MAReverbNode, b:MAReverbNode):Bool
	{
		return a.get() == b.get();
	}

	@:noCompletion @:op(A != B) private static inline function notEqualsPointer(a:MAReverbNode, b:MAReverbNode):Bool
	{
		return a.get() != b.get();
	}
}
#end

package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
import lime.system.CFFIPointer;

@:access(lime.system.CFFIPointer)
@:forward
abstract NVGContext(CFFIPointer) from CFFIPointer to CFFIPointer
{
	@:noCompletion @:op(A == B) private static inline function equalsPointer(a:NVGContext, b:NVGContext):Bool
	{
		return a.get() == b.get();
	}

	@:noCompletion @:op(A != B) private static inline function notEqualsPointer(a:NVGContext, b:NVGContext):Bool
	{
		return a.get() != b.get();
	}
}
#end

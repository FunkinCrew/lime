package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
import lime.system.CFFIPointer;

@:access(lime.system.CFFIPointer)
@:forward
abstract NVGLUFramebuffer(CFFIPointer) from CFFIPointer to CFFIPointer
{
	@:noCompletion @:op(A == B) private static inline function equalsPointer(a:NVGLUFramebuffer, b:NVGLUFramebuffer):Bool
	{
		return a.get() == b.get();
	}

	@:noCompletion @:op(A != B) private static inline function notEqualsPointer(a:NVGLUFramebuffer, b:NVGLUFramebuffer):Bool
	{
		return a.get() != b.get();
	}
}
#end

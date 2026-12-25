package lime.graphics;

#if (!lime_doc_gen || lime_bgfx)
#if (lime_doc_gen || (sys && lime_cffi && !doc_gen))
import lime.graphics.nanovg.NVGContext;

@:access(lime.graphics.RenderContext)
@:forward()
@:transitive
abstract NanoVGRenderContext(NVGContext) from NVGContext to NVGContext
{
	@:from private static function fromRenderContext(context:RenderContext):NanoVGRenderContext
	{
		return context.nanovg;
	}
}
#else
@:forward()
@:transitive
abstract NanoVGRenderContext(Dynamic) from Dynamic to Dynamic
{
	@:from private static function fromRenderContext(context:RenderContext):NanoVGRenderContext
	{
		return null;
	}
}
#end
#end

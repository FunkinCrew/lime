package lime.graphics.nanovg;

#if (!lime_doc_gen || lime_nanovg)
import haxe.io.Bytes;

import lime._internal.backend.native.NativeCFFI;
import lime.graphics.bgfx.BGFXTexture;
import lime.system.CFFIPointer;
import lime.text.Font;
import lime.utils.Float32Array;

@:access(lime._internal.backend.native.NativeCFFI)
class NVG
{
	public static function create(_edgeaa:Int, _viewId:Int):NVGContext
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_create(_edgeaa, _viewId);
		#else
		return null;
		#end
	}

	public static function deleteContext(_ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_delete(_ctx);
		#end
	}

	public static function setViewId(_ctx:NVGContext, _viewId:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_set_view_id(_ctx, _viewId);
		#end
	}

	public static function getViewId(_ctx:NVGContext):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_get_view_id(_ctx);
		#else
		return -1;
		#end
	}

	public static function createSizedFrameBufferView(_ctx:NVGContext, _width:Int, _height:Int, _imageFlags:Int, _viewId:Int):NVGLUFramebuffer
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_create_sized_frame_buffer_view(_ctx, _width, _height, _imageFlags, _viewId);
		#else
		return null;
		#end
	}

	public static function createSizedFrameBuffer(_ctx:NVGContext, _width:Int, _height:Int, _imageFlags:Int):NVGLUFramebuffer
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_create_sized_frame_buffer(_ctx, _width, _height, _imageFlags);
		#else
		return null;
		#end
	}

	public static function createFrameBufferView(_ctx:NVGContext, _imageFlags:Int, _viewId:Int):NVGLUFramebuffer
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_create_frame_buffer_view(_ctx, _imageFlags, _viewId);
		#else
		return null;
		#end
	}

	public static function createFrameBuffer(_ctx:NVGContext, _imageFlags:Int):NVGLUFramebuffer
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_create_frame_buffer(_ctx, _imageFlags);
		#else
		return null;
		#end
	}

	public static function setViewFramebuffer(_framebuffer:NVGLUFramebuffer, _viewId:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_set_view_framebuffer(_viewId, _framebuffer);
		#end
	}

	public static function bindFramebuffer(_framebuffer:NVGLUFramebuffer):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_bind_framebuffer(_framebuffer);
		#end
	}

	public static function deleteFramebuffer(_framebuffer:NVGLUFramebuffer):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_delete_framebuffer(_framebuffer);
		#end
	}

	public static function createBgfxTexture(_ctx:NVGContext, _id:BGFXTexture, _width:Int, _height:Int, _flags:Int):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_create_bgfx_texture(_ctx, _id, _width, _height, _flags);
		#else
		return -1;
		#end
	}

	public static function beginFrame(ctx:NVGContext, windowWidth:Float, windowHeight:Float, devicePixelRatio:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_begin_frame(ctx, windowWidth, windowHeight, devicePixelRatio);
		#end
	}

	public static function cancelFrame(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_cancel_frame(ctx);
		#end
	}

	public static function endFrame(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_end_frame(ctx);
		#end
	}

	public static function globalCompositeOperation(ctx:NVGContext, op:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_global_composite_operation(ctx, op);
		#end
	}

	public static function globalCompositeBlendFunc(ctx:NVGContext, sfactor:Int, dfactor:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_global_composite_blend_func(ctx, sfactor, dfactor);
		#end
	}

	public static function globalCompositeBlendFuncSeparate(ctx:NVGContext, srcRGB:Int, dstRGB:Int, srcAlpha:Int, dstAlpha:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_global_composite_blend_func_separate(ctx, srcRGB, dstRGB, srcAlpha, dstAlpha);
		#end
	}

	public static function rgb(r:Int, g:Int, b:Int):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_rgb(color, r, g, b);
		#end

		return color;
	}

	public static function rgbf(r:Float, g:Float, b:Float):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_rgbf(color, r, g, b);
		#end

		return color;
	}

	public static function rgba(r:Int, g:Int, b:Int, a:Int):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_rgba(color, r, g, b, a);
		#end

		return color;
	}

	public static function rgbaf(r:Float, g:Float, b:Float, a:Float):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_rgbaf(color, r, g, b, a);
		#end

		return color;
	}

	public static function lerpRgba(c0:NVGColor, c1:NVGColor, u:Float):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_lerp_rgba(color, c0, c1, u);
		#end

		return color;
	}

	public static function transRgba(c0:NVGColor, a:Int):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_trans_rgba(color, c0, a);
		#end

		return color;
	}

	public static function transRgbaf(c0:NVGColor, a:Float):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_trans_rgbaf(color, c0, a);
		#end

		return color;
	}

	public static function hsl(h:Float, s:Float, l:Float):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_hsl(color, h, s, l);
		#end

		return color;
	}

	public static function hsla(h:Float, s:Float, l:Float, a:Int):NVGColor
	{
		final color:NVGColor = new NVGColor();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_hsla(color, h, s, l, a);
		#end

		return color;
	}

	public static function save(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_save(ctx);
		#end
	}

	public static function restore(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_restore(ctx);
		#end
	}

	public static function reset(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_reset(ctx);
		#end
	}

	public static function shapeAntiAlias(ctx:NVGContext, enabled:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_shape_anti_alias(ctx, enabled);
		#end
	}

	public static function strokeColor(ctx:NVGContext, color:NVGColor):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_stroke_color(ctx, color);
		#end
	}

	public static function strokePaint(ctx:NVGContext, paint:NVGPaint):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_stroke_paint(ctx, paint);
		#end
	}

	public static function fillColor(ctx:NVGContext, color:NVGColor):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_fill_color(ctx, color);
		#end
	}

	public static function fillPaint(ctx:NVGContext, paint:NVGPaint):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_fill_paint(ctx, paint);
		#end
	}

	public static function miterLimit(ctx:NVGContext, limit:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_miter_limit(ctx, limit);
		#end
	}

	public static function strokeWidth(ctx:NVGContext, size:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_stroke_width(ctx, size);
		#end
	}

	public static function lineCap(ctx:NVGContext, cap:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_line_cap(ctx, cap);
		#end
	}

	public static function lineJoin(ctx:NVGContext, join:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_line_join(ctx, join);
		#end
	}

	public static function globalAlpha(ctx:NVGContext, alpha:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_global_alpha(ctx, alpha);
		#end
	}

	public static function resetTransform(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_reset_transform(ctx);
		#end
	}

	public static function transform(ctx:NVGContext, a:Float, b:Float, c:Float, d:Float, e:Float, f:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform(ctx, a, b, c, d, e, f);
		#end
	}

	public static function translate(ctx:NVGContext, x:Float, y:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_translate(ctx, x, y);
		#end
	}

	public static function rotate(ctx:NVGContext, angle:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_rotate(ctx, angle);
		#end
	}

	public static function skewX(ctx:NVGContext, angle:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_skew_x(ctx, angle);
		#end
	}

	public static function skewY(ctx:NVGContext, angle:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_skew_y(ctx, angle);
		#end
	}

	public static function scale(ctx:NVGContext, x:Float, y:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_scale(ctx, x, y);
		#end
	}

	public static function currentTransform(ctx:NVGContext, xform:Float32Array):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_current_transform(ctx, xform);
		#end
	}

	public static function transformIdentity(dst:Float32Array):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_identity(dst);
		#end
	}

	public static function transformTranslate(dst:Float32Array, tx:Float, ty:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_translate(dst, tx, ty);
		#end
	}

	public static function transformScale(dst:Float32Array, sx:Float, sy:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_scale(dst, sx, sy);
		#end
	}

	public static function transformRotate(dst:Float32Array, a:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_rotate(dst, a);
		#end
	}

	public static function transformSkewX(dst:Float32Array, a:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_skew_x(dst, a);
		#end
	}

	public static function transformSkewY(dst:Float32Array, a:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_skew_y(dst, a);
		#end
	}

	public static function transformMultiply(dst:Float32Array, src:Float32Array):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_multiply(dst, src);
		#end
	}

	public static function transformPremultiply(dst:Float32Array, src:Float32Array):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_premultiply(dst, src);
		#end
	}

	public static function transformInverse(dst:Float32Array, src:Float32Array):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_transform_inverse(dst, src);
		#else
		return 0;
		#end
	}

	public static function transformPoint(dstx:Float32Array, dsty:Float32Array, xform:Float32Array, srcx:Float, srcy:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_transform_point(dstx, dsty, xform, srcx, srcy);
		#end
	}

	public static function degToRad(deg:Float):Float
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_deg_to_rad(deg);
		#else
		return 0;
		#end
	}

	public static function radToDeg(rad:Float):Float
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_rad_to_deg(rad);
		#else
		return 0;
		#end
	}

	public static function createImageRGBA(ctx:NVGContext, w:Int, h:Int, imageFlags:Int, data:Bytes):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_create_image_rgba(ctx, w, h, imageFlags, data);
		#else
		return 0;
		#end
	}

	public static function updateImage(ctx:NVGContext, image:Int, data:Bytes):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_update_image(ctx, image, data);
		#end
	}

	public static function imageSize(ctx:NVGContext, image:Int, width:CFFIPointer, height:CFFIPointer):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_image_size(ctx, image, width, height);
		#end
	}

	public static function deleteImage(ctx:NVGContext, image:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_delete_image(ctx, image);
		#end
	}

	public static function linearGradient(ctx:NVGContext, sx:Float, sy:Float, ex:Float, ey:Float, icol:NVGColor, ocol:NVGColor):NVGPaint
	{
		final paint:NVGPaint = new NVGPaint();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_linear_gradient(paint, ctx, sx, sy, ex, ey, icol, ocol);
		#end

		return paint;
	}

	public static function boxGradient(ctx:NVGContext, x:Float, y:Float, w:Float, h:Float, r:Float, f:Float, icol:NVGColor, ocol:NVGColor):NVGPaint
	{
		final paint:NVGPaint = new NVGPaint();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_box_gradient(paint, ctx, x, y, w, h, r, f, icol, ocol);
		#end

		return paint;
	}

	public static function radialGradient(ctx:NVGContext, cx:Float, cy:Float, inR:Float, outR:Float, icol:NVGColor, ocol:NVGColor):NVGPaint
	{
		final paint:NVGPaint = new NVGPaint();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_radial_gradient(paint, ctx, cx, cy, inR, outR, icol, ocol);
		#end

		return paint;
	}

	public static function imagePattern(ctx:NVGContext, ox:Float, oy:Float, ex:Float, ey:Float, angle:Float, image:Int, alpha:Float):NVGPaint
	{
		final paint:NVGPaint = new NVGPaint();

		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_image_pattern(paint, ctx, ox, oy, ex, ey, angle, image, alpha);
		#end

		return paint;
	}

	public static function scissor(ctx:NVGContext, x:Float, y:Float, w:Float, h:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_scissor(ctx, x, y, w, h);
		#end
	}

	public static function intersectScissor(ctx:NVGContext, x:Float, y:Float, w:Float, h:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_intersect_scissor(ctx, x, y, w, h);
		#end
	}

	public static function resetScissor(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_reset_scissor(ctx);
		#end
	}

	public static function beginPath(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_begin_path(ctx);
		#end
	}

	public static function moveTo(ctx:NVGContext, x:Float, y:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_move_to(ctx, x, y);
		#end
	}

	public static function lineTo(ctx:NVGContext, x:Float, y:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_line_to(ctx, x, y);
		#end
	}

	public static function bezierTo(ctx:NVGContext, c1x:Float, c1y:Float, c2x:Float, c2y:Float, x:Float, y:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_bezier_to(ctx, c1x, c1y, c2x, c2y, x, y);
		#end
	}

	public static function quadTo(ctx:NVGContext, cx:Float, cy:Float, x:Float, y:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_quad_to(ctx, cx, cy, x, y);
		#end
	}

	public static function arcTo(ctx:NVGContext, x1:Float, y1:Float, x2:Float, y2:Float, radius:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_arc_to(ctx, x1, y1, x2, y2, radius);
		#end
	}

	public static function closePath(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_close_path(ctx);
		#end
	}

	public static function pathWinding(ctx:NVGContext, dir:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_path_winding(ctx, dir);
		#end
	}

	public static function arc(ctx:NVGContext, cx:Float, cy:Float, r:Float, a0:Float, a1:Float, dir:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_arc(ctx, cx, cy, r, a0, a1, dir);
		#end
	}

	public static function rect(ctx:NVGContext, x:Float, y:Float, w:Float, h:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_rect(ctx, x, y, w, h);
		#end
	}

	public static function roundedRect(ctx:NVGContext, x:Float, y:Float, w:Float, h:Float, r:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_rounded_rect(ctx, x, y, w, h, r);
		#end
	}

	public static function roundedRectVarying(ctx:NVGContext, x:Float, y:Float, w:Float, h:Float, radTopLeft:Float, radTopRight:Float, radBottomRight:Float,
			radBottomLeft:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_rounded_rect_varying(ctx, x, y, w, h, radTopLeft, radTopRight, radBottomRight, radBottomLeft);
		#end
	}

	public static function ellipse(ctx:NVGContext, cx:Float, cy:Float, rx:Float, ry:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_ellipse(ctx, cx, cy, rx, ry);
		#end
	}

	public static function circle(ctx:NVGContext, cx:Float, cy:Float, r:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_circle(ctx, cx, cy, r);
		#end
	}

	public static function fill(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_fill(ctx);
		#end
	}

	public static function stroke(ctx:NVGContext):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_stroke(ctx);
		#end
	}

	public static function createFont(ctx:NVGContext, name:String, face:Font, hinting:NVGFontHinting):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_create_font(ctx, name, face.src, hinting);
		#else
		return -1;
		#end
	}

	public static function findFont(ctx:NVGContext, name:String):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_find_font(ctx, name);
		#else
		return -1;
		#end
	}

	public static function addFallbackFontId(ctx:NVGContext, baseFont:Int, fallbackFont:Int):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_add_fallback_font_id(ctx, baseFont, fallbackFont);
		#else
		return -1;
		#end
	}

	public static function addFallbackFont(ctx:NVGContext, baseFont:String, fallbackFont:String):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_add_fallback_font(ctx, baseFont, fallbackFont);
		#else
		return -1;
		#end
	}

	public static function fontSize(ctx:NVGContext, size:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_font_size(ctx, size);
		#end
	}

	public static function fontBlur(ctx:NVGContext, blur:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_font_blur(ctx, blur);
		#end
	}

	public static function textLetterSpacing(ctx:NVGContext, spacing:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_text_letter_spacing(ctx, spacing);
		#end
	}

	public static function textLineHeight(ctx:NVGContext, lineHeight:Float):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_text_line_height(ctx, lineHeight);
		#end
	}

	public static function textAlign(ctx:NVGContext, align:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_text_align(ctx, align);
		#end
	}

	public static function fontFaceId(ctx:NVGContext, font:Int):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_font_face_id(ctx, font);
		#end
	}

	public static function fontFace(ctx:NVGContext, font:String):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_font_face(ctx, font);
		#end
	}

	public static function text(ctx:NVGContext, x:Float, y:Float, string:String):Float
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_text(ctx, x, y, string);
		#else
		return 0;
		#end
	}

	public static function textBox(ctx:NVGContext, x:Float, y:Float, breakRowWidth:Float, string:String):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_text_box(ctx, x, y, breakRowWidth, string);
		#end
	}

	public static function textBounds(ctx:NVGContext, x:Float, y:Float, string:String, bounds:NVGTextBounds):Float
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_text_bounds(ctx, x, y, string, bounds);
		#else
		return 0;
		#end
	}

	public static function textBoxBounds(ctx:NVGContext, x:Float, y:Float, breakRowWidth:Float, string:String, bounds:NVGTextBounds):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_text_box_bounds(ctx, x, y, breakRowWidth, string, bounds);
		#end
	}

	public static function textGlyphPositions(ctx:NVGContext, x:Float, y:Float, string:String, positions:Array<NVGGlyphPosition>):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_text_glyph_positions(ctx, x, y, string, positions);
		#else
		return 0;
		#end
	}

	public static function textMetrics(ctx:NVGContext, metrics:NVGTextMetrics):Void
	{
		#if (lime_cffi && lime_nanovg && !macro)
		NativeCFFI.lime_nvg_text_metrics(ctx, metrics);
		#end
	}

	public static function textBreakLines(ctx:NVGContext, string:String, breakRowWidth:Float, rows:Array<NVGTextRow>):Int
	{
		#if (lime_cffi && lime_nanovg && !macro)
		return NativeCFFI.lime_nvg_text_break_lines(ctx, string, breakRowWidth, rows);
		#else
		return 0;
		#end
	}
}
#end

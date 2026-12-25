#include <nanovg.h>
#include <nanovg_bgfx.h>
#include <system/CFFIPointer.h>
#include <text/Font.h>
#include <utils/ArrayBufferView.h>
#include <utils/Bytes.h>

namespace lime
{

	void set_nvg_color(value dst, NVGcolor val)
	{
		alloc_field(dst, val_id("r"), alloc_float(val.r));
		alloc_field(dst, val_id("g"), alloc_float(val.g));
		alloc_field(dst, val_id("b"), alloc_float(val.b));
		alloc_field(dst, val_id("a"), alloc_float(val.a));
	}

	NVGcolor val_nvg_color(value inValue)
	{
		if (val_is_null(inValue))
		{
			return nvgRGBAf(0.0f, 0.0f, 0.0f, 0.0f);
		}

		value rVal = val_field(inValue, val_id("r"));
		value gVal = val_field(inValue, val_id("g"));
		value bVal = val_field(inValue, val_id("b"));
		value aVal = val_field(inValue, val_id("a"));

		return nvgRGBAf(val_number(rVal), val_number(gVal), val_number(bVal), val_number(aVal));
	}

	void set_nvg_paint(value dst, NVGpaint val)
	{
		value xform = val_field(dst, val_id("xform"));

		for (int i = 0; i < 6; i++)
		{
			val_array_set_i(xform, i, alloc_float(val.xform[i]));
		}

		value extent = val_field(dst, val_id("extent"));

		for (int i = 0; i < 2; i++)
		{
			val_array_set_i(extent, i, alloc_float(val.extent[i]));
		}

		alloc_field(dst, val_id("radius"), alloc_float(val.radius));

		alloc_field(dst, val_id("feather"), alloc_float(val.feather));

		set_nvg_color(val_field(dst, val_id("innerColor")), val.innerColor);

		set_nvg_color(val_field(dst, val_id("outerColor")), val.outerColor);

		alloc_field(dst, val_id("image"), alloc_int(val.image));
	}

	NVGpaint val_nvg_paint(value inValue)
	{
		NVGpaint paint = {};

		if (val_is_null(inValue))
		{
			return paint;
		}

		value xform = val_field(inValue, val_id("xform"));

		for (int i = 0; i < 6; i++)
		{
			paint.xform[i] = val_number(val_array_i(xform, i));
		}

		value extent = val_field(inValue, val_id("extent"));

		for (int i = 0; i < 2; i++)
		{
			paint.extent[i] = val_number(val_array_i(extent, i));
		}

		paint.radius = val_number(val_field(inValue, val_id("radius")));
		paint.feather = val_number(val_field(inValue, val_id("feather")));
		paint.innerColor = val_nvg_color(val_field(inValue, val_id("innerColor")));
		paint.outerColor = val_nvg_color(val_field(inValue, val_id("outerColor")));
		paint.image = val_int(val_field(inValue, val_id("image")));

		return paint;
	}

	void gc_nvg_context(value handle)
	{
		NVGcontext *ctx = (NVGcontext *)val_data(handle);

		if (ctx)
		{
			nvgDelete(ctx);
		}
	}

	value lime_nvg_create(int _edgeaa, int _viewId)
	{
		NVGcontext *ctx = nvgCreate(_edgeaa, (bgfx::ViewId)_viewId);

		if (!ctx)
		{
			return alloc_null();
		}

		return CFFIPointer(ctx, gc_nvg_context);
	}

	void lime_nvg_delete(value _ctx)
	{
		NVGcontext *ctx = (NVGcontext *)val_data(_ctx);

		if (ctx)
		{
			nvgDelete(ctx);

			free_abstract(_ctx);
		}
	}

	void lime_nvg_set_view_id(value _ctx, int _viewId)
	{
		nvgSetViewId((NVGcontext *)val_data(_ctx), (bgfx::ViewId)_viewId);
	}

	int lime_nvg_get_view_id(value _ctx)
	{
		return (int)nvgGetViewId((NVGcontext *)val_data(_ctx));
	}

	void gc_nvg_framebuffer(value handle)
	{
		NVGLUframebuffer *framebuffer = (NVGLUframebuffer *)val_data(handle);

		if (framebuffer)
		{
			nvgluDeleteFramebuffer(framebuffer);
		}
	}

	value lime_create_sized_frame_buffer_view(value _ctx, int _width, int _height, int _imageFlags, int _viewId)
	{
		NVGLUframebuffer *framebuffer = nvgluCreateFramebuffer((NVGcontext *)val_data(_ctx), _width, _height, _imageFlags, (bgfx::ViewId)_viewId);

		if (!framebuffer)
		{
			return alloc_null();
		}

		return CFFIPointer(framebuffer, gc_nvg_framebuffer);
	}

	value lime_create_sized_frame_buffer(value _ctx, int _width, int _height, int _imageFlags)
	{
		NVGLUframebuffer *framebuffer = nvgluCreateFramebuffer((NVGcontext *)val_data(_ctx), _width, _height, _imageFlags);

		if (!framebuffer)
		{
			return alloc_null();
		}

		return CFFIPointer(framebuffer, gc_nvg_framebuffer);
	}

	value lime_create_frame_buffer_view(value _ctx, int _imageFlags, int _viewId)
	{
		NVGLUframebuffer *framebuffer = nvgluCreateFramebuffer((NVGcontext *)val_data(_ctx), _imageFlags, (bgfx::ViewId)_viewId);

		if (!framebuffer)
		{
			return alloc_null();
		}

		return CFFIPointer(framebuffer, gc_nvg_framebuffer);
	}

	value lime_create_frame_buffer(value _ctx, int _imageFlags)
	{
		NVGLUframebuffer *framebuffer = nvgluCreateFramebuffer((NVGcontext *)val_data(_ctx), _imageFlags);

		if (!framebuffer)
		{
			return alloc_null();
		}

		return CFFIPointer(framebuffer, gc_nvg_framebuffer);
	}

	void lime_nvg_bind_framebuffer(value _framebuffer)
	{
		nvgluBindFramebuffer((NVGLUframebuffer *)val_data(_framebuffer));
	}

	void lime_nvg_delete_framebuffer(value _framebuffer)
	{
		NVGLUframebuffer *framebuffer = (NVGLUframebuffer *)val_data(_framebuffer);

		if (framebuffer)
		{
			nvgluDeleteFramebuffer(framebuffer);

			free_abstract(_framebuffer);
		}
	}

	void lime_nvg_set_view_framebuffer(int _viewId, value _framebuffer)
	{
		nvgluSetViewFramebuffer((bgfx::ViewId)_viewId, (NVGLUframebuffer *)val_data(_framebuffer));
	}

	int lime_nvg_create_bgfx_texture(value _ctx, value _id, int _width, int _height, int _flags)
	{
		bgfx::TextureHandle id = BGFX_INVALID_HANDLE;

		if (!val_is_null(_id))
		{
			id = *(bgfx::TextureHandle *)val_data(_id);
		}

		return nvgCreateBgfxTexture((NVGcontext *)val_data(_ctx), id, _width, _height, _flags);
	}

	void lime_nvg_begin_frame(value ctx, double windowWidth, double windowHeight, double devicePixelRatio)
	{
		nvgBeginFrame((NVGcontext *)val_data(ctx), windowWidth, windowHeight, devicePixelRatio);
	}

	void lime_nvg_cancel_frame(value ctx)
	{
		nvgCancelFrame((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_end_frame(value ctx)
	{
		nvgEndFrame((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_global_composite_operation(value ctx, int op)
	{
		nvgGlobalCompositeOperation((NVGcontext *)val_data(ctx), op);
	}

	void lime_nvg_global_composite_blend_func(value ctx, int sfactor, int dfactor)
	{
		nvgGlobalCompositeBlendFunc((NVGcontext *)val_data(ctx), sfactor, dfactor);
	}

	void lime_nvg_global_composite_blend_func_separate(value ctx, int srcRGB, int dstRGB, int srcAlpha, int dstAlpha)
	{
		nvgGlobalCompositeBlendFuncSeparate((NVGcontext *)val_data(ctx), srcRGB, dstRGB, srcAlpha, dstAlpha);
	}

	void lime_nvg_rgb(value dst, int r, int g, int b)
	{
		set_nvg_color(dst, nvgRGB(r, g, b));
	}

	void lime_nvg_rgbf(value dst, double r, double g, double b)
	{
		set_nvg_color(dst, nvgRGBf(r, g, b));
	}

	void lime_nvg_rgba(value dst, int r, int g, int b, int a)
	{
		set_nvg_color(dst, nvgRGBA(r, g, b, a));
	}

	void lime_nvg_rgbaf(value dst, double r, double g, double b, double a)
	{
		set_nvg_color(dst, nvgRGBAf(r, g, b, a));
	}

	void lime_nvg_lerp_rgba(value dst, value c0, value c1, double u)
	{
		set_nvg_color(dst, nvgLerpRGBA(val_nvg_color(c0), val_nvg_color(c1), u));
	}

	void lime_nvg_trans_rgba(value dst, value c0, int a)
	{
		set_nvg_color(dst, nvgTransRGBA(val_nvg_color(c0), a));
	}

	void lime_nvg_trans_rgbaf(value dst, value c0, double a)
	{
		set_nvg_color(dst, nvgTransRGBAf(val_nvg_color(c0), a));
	}

	void lime_nvg_hsl(value dst, double h, double s, double l)
	{
		set_nvg_color(dst, nvgHSL(h, s, l));
	}

	void lime_nvg_hsla(value dst, double h, double s, double l, int a)
	{
		set_nvg_color(dst, nvgHSLA(h, s, l, a));
	}

	void lime_nvg_save(value ctx)
	{
		nvgSave((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_restore(value ctx)
	{
		nvgRestore((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_reset(value ctx)
	{
		nvgReset((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_shape_anti_alias(value ctx, int enabled)
	{
		nvgShapeAntiAlias((NVGcontext *)val_data(ctx), enabled);
	}

	void lime_nvg_stroke_color(value ctx, value color)
	{
		nvgStrokeColor((NVGcontext *)val_data(ctx), val_nvg_color(color));
	}

	void lime_nvg_stroke_paint(value ctx, value paint)
	{
		nvgStrokePaint((NVGcontext *)val_data(ctx), val_nvg_paint(paint));
	}

	void lime_nvg_fill_color(value ctx, value color)
	{
		nvgFillColor((NVGcontext *)val_data(ctx), val_nvg_color(color));
	}

	void lime_nvg_fill_paint(value ctx, value paint)
	{
		nvgFillPaint((NVGcontext *)val_data(ctx), val_nvg_paint(paint));
	}

	void lime_nvg_miter_limit(value ctx, double limit)
	{
		nvgMiterLimit((NVGcontext *)val_data(ctx), limit);
	}

	void lime_nvg_stroke_width(value ctx, double size)
	{
		nvgStrokeWidth((NVGcontext *)val_data(ctx), size);
	}

	void lime_nvg_line_cap(value ctx, int cap)
	{
		nvgLineCap((NVGcontext *)val_data(ctx), cap);
	}

	void lime_nvg_line_join(value ctx, int join)
	{
		nvgLineJoin((NVGcontext *)val_data(ctx), join);
	}

	void lime_nvg_global_alpha(value ctx, double alpha)
	{
		nvgGlobalAlpha((NVGcontext *)val_data(ctx), alpha);
	}

	void lime_nvg_reset_transform(value ctx)
	{
		nvgResetTransform((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_transform(value ctx, double a, double b, double c, double d, double e, double f)
	{
		nvgTransform((NVGcontext *)val_data(ctx), a, b, c, d, e, f);
	}

	void lime_nvg_translate(value ctx, double x, double y)
	{
		nvgTranslate((NVGcontext *)val_data(ctx), x, y);
	}

	void lime_nvg_rotate(value ctx, double angle)
	{
		nvgRotate((NVGcontext *)val_data(ctx), angle);
	}

	void lime_nvg_skew_x(value ctx, double angle)
	{
		nvgSkewX((NVGcontext *)val_data(ctx), angle);
	}

	void lime_nvg_skew_y(value ctx, double angle)
	{
		nvgSkewY((NVGcontext *)val_data(ctx), angle);
	}

	void lime_nvg_scale(value ctx, double x, double y)
	{
		nvgScale((NVGcontext *)val_data(ctx), x, y);
	}

	void lime_nvg_current_transform(value ctx, value xform)
	{
		ArrayBufferView abvXform(xform);

		nvgCurrentTransform((NVGcontext *)val_data(ctx), (float *)abvXform.buffer->b);
	}

	void lime_nvg_transform_identity(value dst)
	{
		ArrayBufferView abvDst(dst);

		nvgTransformIdentity((float *)abvDst.buffer->b);
	}

	void lime_nvg_transform_translate(value dst, double tx, double ty)
	{
		ArrayBufferView abvDst(dst);

		nvgTransformTranslate((float *)abvDst.buffer->b, tx, ty);
	}

	void lime_nvg_transform_scale(value dst, double sx, double sy)
	{
		ArrayBufferView abvDst(dst);

		nvgTransformScale((float *)abvDst.buffer->b, sx, sy);
	}

	void lime_nvg_transform_rotate(value dst, double a)
	{
		ArrayBufferView abvDst(dst);

		nvgTransformRotate((float *)abvDst.buffer->b, a);
	}

	void lime_nvg_transform_skew_x(value dst, double a)
	{
		ArrayBufferView abvDst(dst);

		nvgTransformSkewX((float *)abvDst.buffer->b, a);
	}

	void lime_nvg_transform_skew_y(value dst, double a)
	{
		ArrayBufferView abvDst(dst);

		nvgTransformSkewY((float *)abvDst.buffer->b, a);
	}

	void lime_nvg_transform_multiply(value dst, value src)
	{
		ArrayBufferView abvDst(dst);

		ArrayBufferView abvSrc(src);

		nvgTransformMultiply((float *)abvDst.buffer->b, (float *)abvSrc.buffer->b);
	}

	void lime_nvg_transform_premultiply(value dst, value src)
	{
		ArrayBufferView abvDst(dst);

		ArrayBufferView abvSrc(src);

		nvgTransformPremultiply((float *)abvDst.buffer->b, (float *)abvSrc.buffer->b);
	}

	int lime_nvg_transform_inverse(value dst, value src)
	{
		ArrayBufferView abvDst(dst);

		ArrayBufferView abvSrc(src);

		return nvgTransformInverse((float *)abvDst.buffer->b, (float *)abvSrc.buffer->b);
	}

	void lime_nvg_transform_point(value dstx, value dsty, value xform, double srcx, double srcy)
	{
		ArrayBufferView abvDstX(dstx);

		ArrayBufferView abvDstY(dsty);

		ArrayBufferView abvXform(xform);

		nvgTransformPoint((float *)abvDstX.buffer->b, (float *)abvDstY.buffer->b, (float *)abvXform.buffer->b, srcx, srcy);
	}

	double lime_nvg_deg_to_rad(double deg)
	{
		return nvgDegToRad(deg);
	}

	double lime_nvg_rad_to_deg(double rad)
	{
		return nvgRadToDeg(rad);
	}

	int lime_nvg_create_image_rgba(value ctx, int w, int h, int imageFlags, value data)
	{
		Bytes bytes(data);

		return nvgCreateImageRGBA((NVGcontext *)val_data(ctx), w, h, imageFlags, bytes.b);
	}

	void lime_nvg_update_image(value ctx, int image, value data)
	{
		Bytes bytes(data);

		nvgUpdateImage((NVGcontext *)val_data(ctx), image, bytes.b);
	}

	void lime_nvg_image_size(value ctx, int image, value width, value height)
	{
		nvgImageSize((NVGcontext *)val_data(ctx), image, (int *)val_data(width), (int *)val_data(height));
	}

	void lime_nvg_delete_image(value ctx, int image)
	{
		nvgDeleteImage((NVGcontext *)val_data(ctx), image);
	}

	void lime_nvg_linear_gradient(value dst, value ctx, double sx, double sy, double ex, double ey, value icol, value ocol)
	{
		set_nvg_paint(dst, nvgLinearGradient((NVGcontext *)val_data(ctx), sx, sy, ex, ey, val_nvg_color(icol), val_nvg_color(ocol)));
	}

	void lime_nvg_box_gradient(value dst, value ctx, double x, double y, double w, double h, double r, double f, value icol, value ocol)
	{
		set_nvg_paint(dst, nvgBoxGradient((NVGcontext *)val_data(ctx), x, y, w, h, r, f, val_nvg_color(icol), val_nvg_color(ocol)));
	}

	void lime_nvg_radial_gradient(value dst, value ctx, double cx, double cy, double inr, double outr, value icol, value ocol)
	{
		set_nvg_paint(dst, nvgRadialGradient((NVGcontext *)val_data(ctx), cx, cy, inr, outr, val_nvg_color(icol), val_nvg_color(ocol)));
	}

	void lime_nvg_image_pattern(value dst, value ctx, double ox, double oy, double ex, double ey, double angle, int image, double alpha)
	{
		set_nvg_paint(dst, nvgImagePattern((NVGcontext *)val_data(ctx), ox, oy, ex, ey, angle, image, alpha));
	}

	void lime_nvg_scissor(value ctx, double x, double y, double w, double h)
	{
		nvgScissor((NVGcontext *)val_data(ctx), x, y, w, h);
	}

	void lime_nvg_intersect_scissor(value ctx, double x, double y, double w, double h)
	{
		nvgIntersectScissor((NVGcontext *)val_data(ctx), x, y, w, h);
	}

	void lime_nvg_reset_scissor(value ctx)
	{
		nvgResetScissor((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_begin_path(value ctx)
	{
		nvgBeginPath((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_move_to(value ctx, double x, double y)
	{
		nvgMoveTo((NVGcontext *)val_data(ctx), x, y);
	}

	void lime_nvg_line_to(value ctx, double x, double y)
	{
		nvgLineTo((NVGcontext *)val_data(ctx), x, y);
	}

	void lime_nvg_bezier_to(value ctx, double c1x, double c1y, double c2x, double c2y, double x, double y)
	{
		nvgBezierTo((NVGcontext *)val_data(ctx), c1x, c1y, c2x, c2y, x, y);
	}

	void lime_nvg_quad_to(value ctx, double cx, double cy, double x, double y)
	{
		nvgQuadTo((NVGcontext *)val_data(ctx), cx, cy, x, y);
	}

	void lime_nvg_arc_to(value ctx, double x1, double y1, double x2, double y2, double radius)
	{
		nvgArcTo((NVGcontext *)val_data(ctx), x1, y1, x2, y2, radius);
	}

	void lime_nvg_close_path(value ctx)
	{
		nvgClosePath((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_path_winding(value ctx, int dir)
	{
		nvgPathWinding((NVGcontext *)val_data(ctx), dir);
	}

	void lime_nvg_arc(value ctx, double cx, double cy, double r, double a0, double a1, int dir)
	{
		nvgArc((NVGcontext *)val_data(ctx), cx, cy, r, a0, a1, dir);
	}

	void lime_nvg_rect(value ctx, double x, double y, double w, double h)
	{
		nvgRect((NVGcontext *)val_data(ctx), x, y, w, h);
	}

	void lime_nvg_rounded_rect(value ctx, double x, double y, double w, double h, double r)
	{
		nvgRoundedRect((NVGcontext *)val_data(ctx), x, y, w, h, r);
	}

	void lime_nvg_rounded_rect_varying(value ctx, double x, double y, double w, double h, double radTopLeft, double radTopRight, double radBottomRight, double radBottomLeft)
	{
		nvgRoundedRectVarying((NVGcontext *)val_data(ctx), x, y, w, h, radTopLeft, radTopRight, radBottomRight, radBottomLeft);
	}

	void lime_nvg_ellipse(value ctx, double cx, double cy, double rx, double ry)
	{
		nvgEllipse((NVGcontext *)val_data(ctx), cx, cy, rx, ry);
	}

	void lime_nvg_circle(value ctx, double cx, double cy, double r)
	{
		nvgCircle((NVGcontext *)val_data(ctx), cx, cy, r);
	}

	void lime_nvg_fill(value ctx)
	{
		nvgFill((NVGcontext *)val_data(ctx));
	}

	void lime_nvg_stroke(value ctx)
	{
		nvgStroke((NVGcontext *)val_data(ctx));
	}

	int lime_nvg_create_font(value ctx, value name, value face, int hinting)
	{
		Font *font = (Font *)val_data(face);

		if (!font)
		{
			return -1;
		}

		return nvgCreateFontFace((NVGcontext *)val_data(ctx), val_string(name), (void *)font->face, hinting);
	}

	int lime_nvg_find_font(value ctx, value name)
	{
		return nvgFindFont((NVGcontext *)val_data(ctx), val_string(name));
	}

	int lime_nvg_add_fallback_font_id(value ctx, int baseFont, int fallbackFont)
	{
		return nvgAddFallbackFontId((NVGcontext *)val_data(ctx), baseFont, fallbackFont);
	}

	int lime_nvg_add_fallback_font(value ctx, value baseFont, value fallbackFont)
	{
		return nvgAddFallbackFont((NVGcontext *)val_data(ctx), val_string(baseFont), val_string(fallbackFont));
	}

	void lime_nvg_font_size(value ctx, double size)
	{
		nvgFontSize((NVGcontext *)val_data(ctx), (float)size);
	}

	void lime_nvg_font_blur(value ctx, double blur)
	{
		nvgFontBlur((NVGcontext *)val_data(ctx), (float)blur);
	}

	void lime_nvg_text_letter_spacing(value ctx, double spacing)
	{
		nvgTextLetterSpacing((NVGcontext *)val_data(ctx), (float)spacing);
	}

	void lime_nvg_text_line_height(value ctx, double lineHeight)
	{
		nvgTextLineHeight((NVGcontext *)val_data(ctx), (float)lineHeight);
	}

	void lime_nvg_text_align(value ctx, int align)
	{
		nvgTextAlign((NVGcontext *)val_data(ctx), align);
	}

	void lime_nvg_font_face_id(value ctx, int font)
	{
		nvgFontFaceId((NVGcontext *)val_data(ctx), font);
	}

	void lime_nvg_font_face(value ctx, value font)
	{
		nvgFontFace((NVGcontext *)val_data(ctx), val_string(font));
	}

	double lime_nvg_text(value ctx, double x, double y, value string)
	{
		return nvgText((NVGcontext *)val_data(ctx), x, y, val_string(string), NULL);
	}

	void lime_nvg_text_box(value ctx, double x, double y, double breakRowWidth, value string)
	{
		nvgTextBox((NVGcontext *)val_data(ctx), x, y, breakRowWidth, val_string(string), NULL);
	}

	double lime_nvg_text_bounds(value ctx, double x, double y, value string, value obj)
	{
		float bounds[4];

		double width = nvgTextBounds((NVGcontext *)val_data(ctx), x, y, val_string(string), NULL, bounds);

		if (!val_is_null(obj))
		{
			alloc_field(obj, val_id("xmin"), alloc_float(bounds[0]));
			alloc_field(obj, val_id("ymin"), alloc_float(bounds[1]));
			alloc_field(obj, val_id("xmax"), alloc_float(bounds[2]));
			alloc_field(obj, val_id("ymax"), alloc_float(bounds[3]));
		}

		return width;
	}

	void lime_nvg_text_box_bounds(value ctx, double x, double y, double breakRowWidth, value string, value obj)
	{
		float bounds[4];

		nvgTextBoxBounds((NVGcontext *)val_data(ctx), x, y, breakRowWidth, val_string(string), NULL, bounds);

		if (!val_is_null(obj))
		{
			alloc_field(obj, val_id("xmin"), alloc_float(bounds[0]));
			alloc_field(obj, val_id("ymin"), alloc_float(bounds[1]));
			alloc_field(obj, val_id("xmax"), alloc_float(bounds[2]));
			alloc_field(obj, val_id("ymax"), alloc_float(bounds[3]));
		}
	}

	int lime_nvg_text_glyph_positions(value ctx, double x, double y, value string, value positions)
	{
		const char *str = val_string(string);

		int maxPositions = val_array_size(positions);

		if (maxPositions <= 0)
		{
			return 0;
		}

		NVGglyphPosition *glyphs = (NVGglyphPosition *)malloc(sizeof(NVGglyphPosition) * maxPositions);

		if (!glyphs)
		{
			return 0;
		}

		int count = nvgTextGlyphPositions((NVGcontext *)val_data(ctx), x, y, str, NULL, glyphs, maxPositions);

		for (int i = 0; i < count; i++)
		{
			alloc_field(val_array_i(positions, i), val_id("str"), alloc_string(glyphs[i].str));
			alloc_field(val_array_i(positions, i), val_id("x"), alloc_float(glyphs[i].x));
			alloc_field(val_array_i(positions, i), val_id("minx"), alloc_float(glyphs[i].minx));
			alloc_field(val_array_i(positions, i), val_id("maxx"), alloc_float(glyphs[i].maxx));
		}

		free(glyphs);

		return count;
	}

	void lime_nvg_text_metrics(value ctx, value metrics)
	{
		float ascender = 0.0f;
		float descender = 0.0f;
		float lineh = 0.0f;

		nvgTextMetrics((NVGcontext *)val_data(ctx), &ascender, &descender, &lineh);

		if (!val_is_null(metrics))
		{
			alloc_field(metrics, val_id("ascender"), alloc_float(ascender));
			alloc_field(metrics, val_id("descender"), alloc_float(descender));
			alloc_field(metrics, val_id("lineh"), alloc_float(lineh));
		}
	}

	int lime_nvg_text_break_lines(value ctx, value string, double breakRowWidth, value rows)
	{
		const char *str = val_string(string);

		int maxRows = val_array_size(rows);

		if (maxRows <= 0)
		{
			return 0;
		}

		NVGtextRow *textRows = (NVGtextRow *)malloc(sizeof(NVGtextRow) * maxRows);

		if (!textRows)
		{
			return 0;
		}

		int count = nvgTextBreakLines((NVGcontext *)val_data(ctx), str, NULL, breakRowWidth, textRows, maxRows);

		for (int i = 0; i < count; i++)
		{
			value dst = val_array_i(rows, i);

			alloc_field(dst, val_id("start"), alloc_string(textRows[i].start));
			alloc_field(dst, val_id("end"), alloc_string(textRows[i].end));
			alloc_field(dst, val_id("next"), alloc_string(textRows[i].next));
			alloc_field(dst, val_id("width"), alloc_float(textRows[i].width));
			alloc_field(dst, val_id("minx"), alloc_float(textRows[i].minx));
			alloc_field(dst, val_id("maxx"), alloc_float(textRows[i].maxx));
		}

		free(textRows);

		return count;
	}

	DEFINE_PRIME2(lime_nvg_create);
	DEFINE_PRIME1v(lime_nvg_delete);
	DEFINE_PRIME2v(lime_nvg_set_view_id);
	DEFINE_PRIME1(lime_nvg_get_view_id);
	DEFINE_PRIME5(lime_create_sized_frame_buffer_view);
	DEFINE_PRIME4(lime_create_sized_frame_buffer);
	DEFINE_PRIME3(lime_create_frame_buffer_view);
	DEFINE_PRIME2(lime_create_frame_buffer);
	DEFINE_PRIME1v(lime_nvg_bind_framebuffer);
	DEFINE_PRIME1v(lime_nvg_delete_framebuffer);
	DEFINE_PRIME2v(lime_nvg_set_view_framebuffer);
	DEFINE_PRIME5(lime_nvg_create_bgfx_texture);
	DEFINE_PRIME4v(lime_nvg_begin_frame);
	DEFINE_PRIME1v(lime_nvg_cancel_frame);
	DEFINE_PRIME1v(lime_nvg_end_frame);
	DEFINE_PRIME2v(lime_nvg_global_composite_operation);
	DEFINE_PRIME3v(lime_nvg_global_composite_blend_func);
	DEFINE_PRIME5v(lime_nvg_global_composite_blend_func_separate);
	DEFINE_PRIME4v(lime_nvg_rgb);
	DEFINE_PRIME4v(lime_nvg_rgbf);
	DEFINE_PRIME5v(lime_nvg_rgba);
	DEFINE_PRIME5v(lime_nvg_rgbaf);
	DEFINE_PRIME4v(lime_nvg_lerp_rgba);
	DEFINE_PRIME3v(lime_nvg_trans_rgba);
	DEFINE_PRIME3v(lime_nvg_trans_rgbaf);
	DEFINE_PRIME4v(lime_nvg_hsl);
	DEFINE_PRIME5v(lime_nvg_hsla);
	DEFINE_PRIME1v(lime_nvg_save);
	DEFINE_PRIME1v(lime_nvg_restore);
	DEFINE_PRIME1v(lime_nvg_reset);
	DEFINE_PRIME2v(lime_nvg_shape_anti_alias);
	DEFINE_PRIME2v(lime_nvg_stroke_color);
	DEFINE_PRIME2v(lime_nvg_stroke_paint);
	DEFINE_PRIME2v(lime_nvg_fill_color);
	DEFINE_PRIME2v(lime_nvg_fill_paint);
	DEFINE_PRIME2v(lime_nvg_miter_limit);
	DEFINE_PRIME2v(lime_nvg_stroke_width);
	DEFINE_PRIME2v(lime_nvg_line_cap);
	DEFINE_PRIME2v(lime_nvg_line_join);
	DEFINE_PRIME2v(lime_nvg_global_alpha);
	DEFINE_PRIME1v(lime_nvg_reset_transform);
	DEFINE_PRIME7v(lime_nvg_transform);
	DEFINE_PRIME3v(lime_nvg_translate);
	DEFINE_PRIME2v(lime_nvg_rotate);
	DEFINE_PRIME2v(lime_nvg_skew_x);
	DEFINE_PRIME2v(lime_nvg_skew_y);
	DEFINE_PRIME3v(lime_nvg_scale);
	DEFINE_PRIME2v(lime_nvg_current_transform);
	DEFINE_PRIME1v(lime_nvg_transform_identity);
	DEFINE_PRIME3v(lime_nvg_transform_translate);
	DEFINE_PRIME3v(lime_nvg_transform_scale);
	DEFINE_PRIME2v(lime_nvg_transform_rotate);
	DEFINE_PRIME2v(lime_nvg_transform_skew_x);
	DEFINE_PRIME2v(lime_nvg_transform_skew_y);
	DEFINE_PRIME2v(lime_nvg_transform_multiply);
	DEFINE_PRIME2v(lime_nvg_transform_premultiply);
	DEFINE_PRIME2(lime_nvg_transform_inverse);
	DEFINE_PRIME5v(lime_nvg_transform_point);
	DEFINE_PRIME1(lime_nvg_deg_to_rad);
	DEFINE_PRIME1(lime_nvg_rad_to_deg);
	DEFINE_PRIME5(lime_nvg_create_image_rgba);
	DEFINE_PRIME3v(lime_nvg_update_image);
	DEFINE_PRIME4v(lime_nvg_image_size);
	DEFINE_PRIME2v(lime_nvg_delete_image);
	DEFINE_PRIME8v(lime_nvg_linear_gradient);
	DEFINE_PRIME10v(lime_nvg_box_gradient);
	DEFINE_PRIME8v(lime_nvg_radial_gradient);
	DEFINE_PRIME9v(lime_nvg_image_pattern);
	DEFINE_PRIME5v(lime_nvg_scissor);
	DEFINE_PRIME5v(lime_nvg_intersect_scissor);
	DEFINE_PRIME1v(lime_nvg_reset_scissor);
	DEFINE_PRIME1v(lime_nvg_begin_path);
	DEFINE_PRIME3v(lime_nvg_move_to);
	DEFINE_PRIME3v(lime_nvg_line_to);
	DEFINE_PRIME7v(lime_nvg_bezier_to);
	DEFINE_PRIME5v(lime_nvg_quad_to);
	DEFINE_PRIME6v(lime_nvg_arc_to);
	DEFINE_PRIME1v(lime_nvg_close_path);
	DEFINE_PRIME2v(lime_nvg_path_winding);
	DEFINE_PRIME7v(lime_nvg_arc);
	DEFINE_PRIME5v(lime_nvg_rect);
	DEFINE_PRIME6v(lime_nvg_rounded_rect);
	DEFINE_PRIME9v(lime_nvg_rounded_rect_varying);
	DEFINE_PRIME5v(lime_nvg_ellipse);
	DEFINE_PRIME4v(lime_nvg_circle);
	DEFINE_PRIME1v(lime_nvg_fill);
	DEFINE_PRIME1v(lime_nvg_stroke);
	DEFINE_PRIME4(lime_nvg_create_font);
	DEFINE_PRIME2(lime_nvg_find_font);
	DEFINE_PRIME3(lime_nvg_add_fallback_font_id);
	DEFINE_PRIME3(lime_nvg_add_fallback_font);
	DEFINE_PRIME2v(lime_nvg_font_size);
	DEFINE_PRIME2v(lime_nvg_font_blur);
	DEFINE_PRIME2v(lime_nvg_text_letter_spacing);
	DEFINE_PRIME2v(lime_nvg_text_line_height);
	DEFINE_PRIME2v(lime_nvg_text_align);
	DEFINE_PRIME2v(lime_nvg_font_face_id);
	DEFINE_PRIME2v(lime_nvg_font_face);
	DEFINE_PRIME4(lime_nvg_text);
	DEFINE_PRIME5v(lime_nvg_text_box);
	DEFINE_PRIME5(lime_nvg_text_bounds);
	DEFINE_PRIME6v(lime_nvg_text_box_bounds);
	DEFINE_PRIME5(lime_nvg_text_glyph_positions);
	DEFINE_PRIME2v(lime_nvg_text_metrics);
	DEFINE_PRIME4(lime_nvg_text_break_lines);

} // namespace lime

extern "C" int lime_nvg_register_prims()
{
	return 0;
}

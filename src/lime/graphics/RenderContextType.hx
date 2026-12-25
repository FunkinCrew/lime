package lime.graphics;

/**
	An enum for possible render context types
**/
enum abstract RenderContextType(String) from String to String
{
	/**
		Describes an HTML5 canvas render context
	**/
	var CANVAS = "canvas";

	/**
		Describes an OpenGL render context
	**/
	var OPENGL = "opengl";

	/**
		Describes an OpenGL ES render context
	**/
	var OPENGLES = "opengles";

	/**
		Describes a WebGL render context
	**/
	var WEBGL = "webgl";

	/**
		Describes a BGFX render context
	**/
	var BGFX = "bgfx";

	/**
		Describes a NanoVG render context
	**/
	var NANOVG = "nanovg";

	/**
		Describes a custom render context
	**/
	var CUSTOM = "custom";
}

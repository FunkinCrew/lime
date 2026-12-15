package lime._internal.macros;

#if macro
import haxe.macro.Context;

import sys.FileSystem;
import sys.io.File;

class BGFXShaderMacro
{
	public static function embed():Void
	{
		if (Context.defined('lime_bgfx'))
		{
			final name:String = 'bgfx_shader.sh';

			if (Context.getResources().exists(name))
				return;

			Context.addResource(name, File.getBytes(Context.resolvePath('lime/_internal/macros/bgfx/shader.sh')));
		}
	}
}
#end

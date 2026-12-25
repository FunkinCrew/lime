package lime._internal.macros;

#if macro
import haxe.macro.Context;

import sys.FileSystem;
import sys.io.File;

class BGFXShaderMacro
{
	public static function embed():Void
	{
		if (Context.defined('native'))
		{
			final name:String = 'bgfx_shader.sh';

			if (Context.getResources().exists(name))
				return;

			Context.addResource(name, File.getBytes(Context.resolvePath('../project/lib/bgfx/src/bgfx_shader.sh')));
		}
	}
}
#end

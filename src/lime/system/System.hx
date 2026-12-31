package lime.system;

import haxe.io.Path;
import haxe.Constraints;

import lime._internal.backend.native.NativeCFFI;
import lime.app.Application;
import lime.graphics.RenderContextAttributes;
import lime.math.Rectangle;
import lime.ui.WindowAttributes;
import lime.utils.ArrayBuffer;
import lime.utils.UInt8Array;
import lime.utils.UInt16Array;

#if ((js && html5) || electron)
import js.html.Element;
import js.Browser;
#end

#if sys
import sys.io.Process;
#end

/**
	Access operating system level settings and operations.
**/
@:access(lime._internal.backend.native.NativeCFFI)
@:access(lime.system.Display)
@:access(lime.system.DisplayMode)
#if (cpp && windows && !lime_disable_gpu_hint)
@:cppFileCode('
#if defined(HX_WINDOWS) && !defined(__MINGW32__)
extern "C" {
	_declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
	_declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif
')
#end
class System
{
	/**
		Determines if the screen saver is allowed to start or not.
	**/
	public static var allowScreenTimeout(get, set):Bool;

	/**
		The path to the directory where the application is installed, along with
		its supporting files. In many cases, this directory is read-only, and
		attempts to write to files, create new files, or delete files in this
		directory are likely fail.
	**/
	public static var applicationDirectory(get, never):String;

	/**
		The application's dedicated storage directory, which unique to each
		application and user. Useful for storing settings on a user-specific
		and application-specific basis.

		This directory may or may not be removed when the application is
		uninstalled, and it depends on the platform and installer technology
		that is used.
	**/
	public static var applicationStorageDirectory(get, never):String;

	/**
		The application's dedicated external storage directory, only supported on Android.
	**/
	public static var applicationExternalStorageDirectory(get, never):String;

	/**
		The path to the directory containing the user's desktop.
	**/
	public static var desktopDirectory(get, never):String;

	/**
		The model name of the current device.
	**/
	public static var deviceModel(get, never):String;

	/**
		The manufacturer name of the current device.
	**/
	public static var deviceVendor(get, never):String;

	/**
		The form factor of the current device.
	**/
	public static var deviceFormFactor(get, never):FormFactor;

	/**
		The path to the directory containing the user's documents.
	**/
	public static var documentsDirectory(get, never):String;

	/**
		The platform's default endianness for bytes.
	**/
	public static var endianness(get, never):Endian;

	/**
		The path to the directory where fonts are installed.
	**/
	public static var fontsDirectory(get, never):String;

	/**
		The number of available video displays.
	**/
	public static var numDisplays(get, never):Int;

	/**
		The label of the current platform.
	**/
	public static var platformLabel(get, never):String;

	/**
		The name of the current platform.
	**/
	public static var platformName(get, never):String;

	/**
		The version of the current operating system.
	**/
	public static var platformVersion(get, never):String;

	/**
		The API level of the current device, only supported on Android.
	**/
	public static var sdkVersion(get, never):Int;

	/**
		The path to the user's home directory.
	**/
	public static var userDirectory(get, never):String;

	/**
		The user and app specific path where cache files can be written.
	**/
	public static var cacheDirectory(get, never):String;

	@:noCompletion private static var __applicationDirectory:String;
	@:noCompletion private static var __applicationEntryPoint:Map<String, Function>;
	@:noCompletion private static var __applicationStorageDirectory:String;
	@:noCompletion private static var __applicationExternalStorageDirectory:String;
	@:noCompletion private static var __desktopDirectory:String;
	@:noCompletion private static var __deviceModel:String;
	@:noCompletion private static var __deviceVendor:String;
	@:noCompletion private static var __directories = new Map<SystemDirectory, String>();
	@:noCompletion private static var __documentsDirectory:String;
	@:noCompletion private static var __endianness:Endian;
	@:noCompletion private static var __fontsDirectory:String;
	@:noCompletion private static var __platformLabel:String;
	@:noCompletion private static var __platformName:String;
	@:noCompletion private static var __platformVersion:String;
	@:noCompletion private static var __userDirectory:String;
	@:noCompletion private static var __cacheDirectory:String;

	#if (js && html5)
	@:keep @:expose("lime.embed")
	public static function embed(projectName:String, element:Dynamic, width:Null<Int> = null, height:Null<Int> = null, config:Dynamic = null):Void
	{
		if (__applicationEntryPoint == null)
			return;

		if (__applicationEntryPoint.exists(projectName))
		{
			var htmlElement:Element = null;

			if ((element is String))
			{
				htmlElement = cast Browser.document.getElementById(element);
			}
			else
			{
				htmlElement = cast element;
			}

			if (htmlElement == null)
			{
				Browser.window.console.log("[lime.embed] ERROR: Cannot find target element: " + element);
				return;
			}

			if (width == null)
			{
				width = 0;
			}

			if (height == null)
			{
				height = 0;
			}

			if (config == null)
				config = {};

			if (Reflect.hasField(config, "background") && (config.background is String))
			{
				var background = StringTools.replace(Std.string(config.background), "#", "");

				if (background.indexOf("0x") > -1)
				{
					config.background = Std.parseInt(background);
				}
				else
				{
					config.background = Std.parseInt("0x" + background);
				}
			}

			config.element = htmlElement;
			config.width = width;
			config.height = height;

			__applicationEntryPoint[projectName](config);
		}
	}
	#end

	#if (!lime_doc_gen || sys)
	/**
		Attempts to exit the application. Dispatches `onExit`, and will not
		exit if the event is canceled. When exiting using this method, Lime will
		gracefully shut down a number of subsystems, including (but not limited
		to) audio, graphics, timers, and game controllers.

		To properly exit a Lime application, it's best to call Lime's
		`System.exit()` instead of calling Haxe's built-in `Sys.exit()`. When
		targeting native platforms especially, Lime's is built on C++ libraries
		that expose functions to clean up resources properly on exit. Haxe's
		`Sys.exit()` exits immediately without giving Lime a chance to clean
		things up. With that in mind, the proper and correct way to exit a Lime
		app is by calling `lime.system.System.exit()`, and to avoid using
		`Sys.exit()`.
	**/
	public static function exit(code:Int):Void
	{
		var currentApp = Application.current;

		#if ((sys || (js && html5)) && !macro)
		if (currentApp != null)
		{
			currentApp.onExit.dispatch(code);

			if (currentApp.onExit.canceled)
			{
				return;
			}
		}
		#end

		#if sys
		Sys.exit(code);
		#elseif (js && html5)
		if (currentApp != null && currentApp.window != null)
		{
			currentApp.window.close();
		}
		#end
	}
	#end

	/**
		Whether the application is running on a Chromebook, only supported on Android.
	**/
	public static function isChromebook():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_is_chromebook();
		#else
		return false;
		#end
	}

	/**
		Whether the application is running on a Samsung DeX docking station, only supported on Android.
	**/
	public static function isDeXMode():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_is_dex_mode();
		#else
		return false;
		#end
	}

	/**
		Whether the application is running on Google Play Games on PC, only supported on Android.
	**/
	public static function isGooglePlayOnPC():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_is_google_play_on_pc();
		#else
		return false;
		#end
	}

	/**
		Whether the current platform is Ubuntu Touch, only supported on Linux.
	**/
	public static function isUbuntuTouch():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_is_ubuntu_touch();
		#else
		return false;
		#end
	}

	/**
		Returns information about the video display with the specified ID.
	**/
	public static function getDisplay(id:Int):Display
	{
		#if (lime_cffi && !macro)
		var displayInfo:Dynamic = NativeCFFI.lime_system_get_display(id);

		if (displayInfo != null)
		{
			var display = new Display();
			display.id = id;
			display.name = displayInfo.name;
			display.bounds = new Rectangle(displayInfo.bounds.x, displayInfo.bounds.y, displayInfo.bounds.width, displayInfo.bounds.height);
			display.orientation = displayInfo.orientation;
			display.safeArea = new Rectangle(displayInfo.safeArea.x, displayInfo.safeArea.y, displayInfo.safeArea.width, displayInfo.safeArea.height);
			display.dpi = displayInfo.dpi;
			display.supportedModes = [];

			var displayMode;

			var supportedModes:Array<Dynamic> = displayInfo.supportedModes;

			for (mode in supportedModes)
			{
				displayMode = new DisplayMode(mode.width, mode.height, mode.refreshRate, mode.pixelDensity, mode.refreshRateNumerator,
					mode.refreshRateDenominator);
				display.supportedModes.push(displayMode);
			}

			var mode = displayInfo.currentMode;
			var currentMode = new DisplayMode(mode.width, mode.height, mode.refreshRate, mode.pixelDensity, mode.refreshRateNumerator,
				mode.refreshRateDenominator);

			for (mode in display.supportedModes)
			{
				if (currentMode.width == mode.width && currentMode.height == mode.height && currentMode.refreshRate == mode.refreshRate)
				{
					currentMode = mode;
					break;
				}
			}

			display.currentMode = currentMode;

			return display;
		}
		#elseif (js && html5)
		if (id == 0)
		{
			var display = new Display();
			display.id = 0;
			display.name = "Generic Display";
			display.dpi = 96 * Browser.window.devicePixelRatio;
			display.currentMode = new DisplayMode(Browser.window.screen.width, Browser.window.screen.height, 60, ARGB32);

			if (Browser.window.screen.orientation != null)
			{
				switch (Browser.window.screen.orientation.type)
				{
					case PORTRAIT_PRIMARY:
						display.orientation = PORTRAIT;
					case PORTRAIT_SECONDARY:
						display.orientation = PORTRAIT_FLIPPED;
					case LANDSCAPE_PRIMARY:
						display.orientation = LANDSCAPE;
					case LANDSCAPE_SECONDARY:
						display.orientation = LANDSCAPE_FLIPPED;
					default:
						display.orientation = UNKNOWN;
				}
			}
			else
			{
				display.orientation = UNKNOWN;
			}

			display.supportedModes = [display.currentMode];
			display.bounds = new Rectangle(0, 0, display.currentMode.width, display.currentMode.height);
			display.safeArea = new Rectangle(0, 0, display.currentMode.width, display.currentMode.height);
			return display;
		}
		#end

		return null;
	}

	/**
		The number of milliseconds since the application was initialized.
	**/
	public static function getTimer():Float
	{
		#if (js || electron)
		return Browser.window.performance.now();
		#elseif (lime_cffi && !macro && !neko)
		return NativeCFFI.lime_system_get_timer() / 1e+6;
		#elseif cpp
		return untyped __global__.__time_stamp() * 1000;
		#elseif sys
		return Sys.time() * 1000;
		#else
		return 0;
		#end
	}

	/**
		The system theme, if it can be detected.
	**/
	public static function getTheme():Theme
	{
		#if (js || electron)
		if (Browser.window.matchMedia('(prefers-color-scheme: dark)').matches)
		{
			return DARK;
		}
		else if (Browser.window.matchMedia('(prefers-color-scheme: light)').matches)
		{
			return LIGHT;
		}

		return UNKNOWN;
		#elseif (lime_cffi && !macro)
		return cast NativeCFFI.lime_system_get_theme();
		#else
		return UNKNOWN;
		#end
	}

	public static function getPowerInfo():PowerInfo
	{
		#if (lime_cffi && !macro)
		var result:Dynamic = NativeCFFI.lime_system_get_power_info();

		if (result != null)
		{
			var powerInfo:PowerInfo = new PowerInfo();
			powerInfo.percent = result.percent;
			powerInfo.state = result.state;
			return powerInfo;
		}
		#end

		return null;
	}

	#if (!lime_doc_gen || lime_cffi)
	public static inline function load(library:String, method:String, args:Int = 0, lazy:Bool = false):Dynamic
	{
		#if !macro
		return CFFI.load(library, method, args, lazy);
		#else
		return null;
		#end
	}
	#end

	/**
		Shows an toast notification, only supported on Android.
	**/
	public static function showToast(message:String, duration:Int, gravity:Int, xoffset:Int, yoffset:Int):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_show_toast(message, duration, gravity, xoffset, yoffset);
		#else
		return false;
		#end
	}

	/**
		Request permissions at runtime, asynchronously, only supported on Android.
	**/
	public static function requestPermission(permission:String, callback:String->Bool->Void):Bool
	{
		#if (lime_cffi && !macro)
		function requestPermissionCallback(permission:String, granted:Bool):Void
		{
			try
			{
				callback(permission, granted);
			}
			catch (e:Dynamic) {}
		}

		return NativeCFFI.lime_system_request_permission(permission, requestPermissionCallback);
		#else
		return false;
		#end
	}

	/**
		Opens a file with the system default application.

		In a web browser, opens a URL with target `_blank`.
	**/
	public static function openFile(path:String):Void
	{
		if (path != null)
		{
			#if (sys && windows)
			Sys.command("start", ["", path]);
			#elseif macos
			Sys.command("/usr/bin/open", [path]);
			#elseif linux
			Sys.command("/usr/bin/xdg-open", [path]);
			#elseif (js && html5)
			Browser.window.open(path, "_blank");
			#elseif (lime_cffi && !macro)
			NativeCFFI.lime_system_open_file(path);
			#end
		}
	}

	/**
		Opens a URL with the specified target web browser window.
	**/
	public static function openURL(url:String, target:String = "_blank"):Void
	{
		if (url != null)
		{
			#if desktop
			openFile(url);
			#elseif (js && html5)
			Browser.window.open(url, target);
			#elseif (lime_cffi && !macro)
			NativeCFFI.lime_system_open_url(url, target);
			#end
		}
	}

	public static function getHint(key:String):String
	{
		if (key != null)
		{
			#if (lime_cffi && !macro)
			return NativeCFFI.lime_system_get_hint(key);
			#end
		}

		return null;
	}

	public static function setHint(key:String, value:String):Void
	{
		if (key != null && value != null)
		{
			#if (lime_cffi && !macro)
			NativeCFFI.lime_system_set_hint(key, value);
			#end
		}
	}

	/**
		Report the user's preferred locale.
	**/
	public static function getPreferredLocales():Array<Locale>
	{
		var preferredLocales:Array<Locale> = [];

		#if (lime_cffi && !macro)
		var locales:Array<Dynamic> = NativeCFFI.lime_system_get_preferred_locales();

		if (locales != null && locales.length > 0)
		{
			for (locale in locales)
			{
				var preferredLocale:Locale = new Locale();
				preferredLocale.language = locale.language;
				preferredLocale.country = locale.country;
				preferredLocales.push(preferredLocale);
			}
		}
		#elseif html5
		var locales:Array<String> = [];

		if (js.Browser.navigator.languages != null && js.Browser.navigator.languages.length > 0)
		{
			locales = js.Browser.navigator.languages;
		}
		else if (js.Browser.navigator.language != null)
		{
			locales = [js.Browser.navigator.language];
		}

		if (locales != null && locales.length > 0)
		{
			for (locale in locales)
			{
				var parts:Array<String> = locale.indexOf("-") != -1 ? locale.split("-") : locale.split("_");

				if (parts.length > 0)
				{
					var preferredLocale:Locale = new Locale();
					preferredLocale.language = parts[0];
					preferredLocale.country = parts.length > 1 ? parts[1] : null;
					preferredLocales.push(preferredLocale);
				}
			}
		}
		#end

		return preferredLocales;
	}

	@:noCompletion private static function __copyMissingFields(target:Dynamic, source:Dynamic):Void
	{
		if (source == null || target == null)
			return;

		for (field in Reflect.fields(source))
		{
			if (!Reflect.hasField(target, field))
			{
				Reflect.setField(target, field, Reflect.field(source, field));
			}
		}
	}

	@:noCompletion private static function __getDirectory(type:SystemDirectory):String
	{
		#if (lime_cffi && !macro)
		if (__directories.exists(type))
		{
			return __directories.get(type);
		}
		else
		{
			var path:String;

			if (type == APPLICATION_STORAGE || type == CACHE)
			{
				var company = "MyCompany";
				var file = "MyApplication";

				if (Application.current != null)
				{
					if (Application.current.meta.exists("company"))
					{
						company = Application.current.meta.get("company");
					}

					if (Application.current.meta.exists("file"))
					{
						file = Application.current.meta.get("file");
					}
				}

				path = NativeCFFI.lime_system_get_directory(type, company, file);
			}
			else
			{
				path = NativeCFFI.lime_system_get_directory(type, null, null);
			}

			#if windows
			var seperator = "\\";
			#else
			var seperator = "/";
			#end

			if (path != null && path.length > 0 && !StringTools.endsWith(path, seperator))
			{
				path += seperator;
			}

			__directories.set(type, path);
			return path;
		}
		#end

		return null;
	}

	@:noCompletion private static function __registerEntryPoint(projectName:String, entryPoint:Function):Void
	{
		if (__applicationEntryPoint == null)
		{
			__applicationEntryPoint = new Map();
		}

		__applicationEntryPoint[projectName] = entryPoint;
	}

	@:noCompletion private static function __runProcess(command:String, args:Array<String> = null):String
	{
		#if sys
		try
		{
			if (args == null)
				args = [];

			var process = new Process(command, args);
			var value = StringTools.trim(process.stdout.readLine().toString());
			process.close();
			return value;
		}
		catch (e:Dynamic) {}
		#end
		return null;
	}

	// Get & Set Methods
	private static function get_allowScreenTimeout():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_get_allow_screen_timeout();
		#else
		return true;
		#end
	}

	private static function set_allowScreenTimeout(value:Bool):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_set_allow_screen_timeout(value);
		#else
		return true;
		#end
	}

	private static function get_applicationDirectory():String
	{
		if (__applicationDirectory == null)
		{
			__applicationDirectory = __getDirectory(APPLICATION);
		}

		return __applicationDirectory;
	}

	private static function get_applicationStorageDirectory():String
	{
		if (__applicationStorageDirectory == null)
		{
			__applicationStorageDirectory = __getDirectory(APPLICATION_STORAGE);
		}

		return __applicationStorageDirectory;
	}

	private static function get_applicationExternalStorageDirectory():String
	{
		if (__applicationExternalStorageDirectory == null)
		{
			__applicationExternalStorageDirectory = __getDirectory(APPLICATION_EXTERNAL_STORAGE);
		}

		return __applicationExternalStorageDirectory;
	}

	private static function get_deviceModel():String
	{
		if (__deviceModel == null)
		{
			#if (lime_cffi && !macro && (windows || ios))
			__deviceModel = NativeCFFI.lime_system_get_device_model();
			#elseif android
			var manufacturer:String = JNI.createStaticField("android/os/Build", "MANUFACTURER", "Ljava/lang/String;").get();
			var model:String = JNI.createStaticField("android/os/Build", "MODEL", "Ljava/lang/String;").get();
			if (manufacturer != null && model != null)
			{
				if (StringTools.startsWith(model.toLowerCase(), manufacturer.toLowerCase()))
				{
					model = StringTools.trim(model.substr(manufacturer.length));
					while (StringTools.startsWith(model, "-"))
					{
						model = StringTools.trim(model.substr(1));
					}
				}
				__deviceModel = model;
			}
			#elseif macos
			__deviceModel = __runProcess("sysctl", ["-n", "hw.model"]);
			#elseif linux
			__deviceModel = __runProcess("cat", ["/sys/devices/virtual/dmi/id/sys_vendor"]);
			#end
		}

		return __deviceModel;
	}

	private static function get_deviceVendor():String
	{
		if (__deviceVendor == null)
		{
			#if (lime_cffi && !macro && windows && !html5)
			__deviceVendor = NativeCFFI.lime_system_get_device_vendor();
			#elseif android
			var vendor:String = JNI.createStaticField("android/os/Build", "MANUFACTURER", "Ljava/lang/String;").get();
			if (vendor != null)
			{
				__deviceVendor = vendor.charAt(0).toUpperCase() + vendor.substr(1);
			}
			#elseif (ios || macos)
			__deviceVendor = "Apple";
			#elseif linux
			__deviceVendor = __runProcess("cat", ["/sys/devices/virtual/dmi/id/product_name"]);
			#end
		}

		return __deviceVendor;
	}

	private static function get_deviceFormFactor():FormFactor
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_get_device_form_factor();
		#else
		return UNKNOWN;
		#end
	}

	private static function get_desktopDirectory():String
	{
		if (__desktopDirectory == null)
		{
			__desktopDirectory = __getDirectory(DESKTOP);
		}

		return __desktopDirectory;
	}

	private static function get_documentsDirectory():String
	{
		if (__documentsDirectory == null)
		{
			__documentsDirectory = __getDirectory(DOCUMENTS);
		}

		return __documentsDirectory;
	}

	private static function get_endianness():Endian
	{
		if (__endianness == null)
		{
			#if (ps3 || wiiu)
			__endianness = BIG_ENDIAN;
			#else
			var arrayBuffer = new ArrayBuffer(2);
			var uint8Array = new UInt8Array(arrayBuffer);
			var uint16array = new UInt16Array(arrayBuffer);
			uint8Array[0] = 0xAA;
			uint8Array[1] = 0xBB;
			if (uint16array[0] == 0xAABB)
				__endianness = BIG_ENDIAN;
			else
				__endianness = LITTLE_ENDIAN;
			#end
		}

		return __endianness;
	}

	private static function get_fontsDirectory():String
	{
		if (__fontsDirectory == null)
		{
			#if windows
			__fontsDirectory = Path.join([Sys.getEnv("WINDIR"), "Fonts"]);
			#elseif macos
			__fontsDirectory = "/Library/Fonts";
			#elseif ios
			__fontsDirectory = "/System/Library/Fonts";
			#elseif android
			__fontsDirectory = "/system/fonts";
			#elseif linux
			__fontsDirectory = "/usr/share/fonts";
			#end
		}

		return __fontsDirectory;
	}

	private static function get_numDisplays():Int
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_get_num_displays();
		#else
		return 1;
		#end
	}

	private static function get_platformLabel():String
	{
		if (__platformLabel == null)
		{
			#if (lime_cffi && !macro && windows && !html5)
			var label:String = NativeCFFI.lime_system_get_platform_label();
			if (label != null)
				__platformLabel = StringTools.trim(label);
			#elseif linux
			__platformLabel = __runProcess("lsb_release", ["-ds"]);
			#else
			var name = System.platformName;
			var version = System.platformVersion;
			if (name != null && version != null)
				__platformLabel = name + " " + version;
			else if (name != null)
				__platformLabel = name;
			#end
		}

		return __platformLabel;
	}

	private static function get_platformName():String
	{
		if (__platformName == null)
		{
			#if windows
			__platformName = "Windows";
			#elseif macos
			__platformName = "macOS";
			#elseif linux
			__platformName = __runProcess("lsb_release", ["-is"]);
			#elseif ios
			__platformName = "iOS";
			#elseif android
			__platformName = "Android";
			#elseif js
			__platformName = "HTML5";
			#end
		}

		return __platformName;
	}

	private static function get_platformVersion():String
	{
		if (__platformVersion == null)
		{
			#if (lime_cffi && !macro && windows && !html5)
			__platformVersion = NativeCFFI.lime_system_get_platform_version();
			#elseif android
			var release = JNI.createStaticField("android/os/Build$VERSION", "RELEASE", "Ljava/lang/String;").get();
			var api = JNI.createStaticField("android/os/Build$VERSION", "SDK_INT", "I").get();
			if (release != null && api != null)
				__platformVersion = release + " (API " + api + ")";
			#elseif (lime_cffi && !macro && ios)
			__platformVersion = NativeCFFI.lime_system_get_platform_version();
			#elseif macos
			__platformVersion = __runProcess("sw_vers", ["-productVersion"]);
			#elseif linux
			__platformVersion = __runProcess("lsb_release", ["-rs"]);
			#end
		}

		return __platformVersion;
	}

	private static function get_sdkVersion():Int
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_system_get_sdk_version();
		#else
		return -1;
		#end
	}

	private static function get_userDirectory():String
	{
		if (__userDirectory == null)
		{
			__userDirectory = __getDirectory(USER);
		}

		return __userDirectory;
	}

	private static function get_cacheDirectory():String
	{
		if (__cacheDirectory == null)
		{
			__cacheDirectory = __getDirectory(CACHE);
		}

		return __cacheDirectory;
	}
}

private enum abstract SystemDirectory(Int) from Int to Int from UInt to UInt
{
	var APPLICATION = 0;
	var APPLICATION_STORAGE = 1;
	var APPLICATION_EXTERNAL_STORAGE = 2;
	var DESKTOP = 3;
	var DOCUMENTS = 4;
	var USER = 5;
	var CACHE = 6;
}

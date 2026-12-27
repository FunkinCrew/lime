package lime.system;

import lime._internal.backend.native.NativeCFFI;
import lime.app.Application;
import lime.app.Event;
import lime.system.CFFI;
import lime.utils.Bytes;
#if (js && html5)
import lime._internal.backend.html5.HTML5Window;
import lime.ui.Window;
#end

/**
	Reads and writes text/data on the system clipboard.
**/
@:access(lime._internal.backend.native.NativeCFFI)
@:access(lime.ui.Window)
class Clipboard
{
	/**
		Dispatched when the clipboard text changes.
	**/
	public static var onUpdate = new Event<Void->Void>();

	#if (!lime_cffi || macro)
	@:noCompletion private static var __text:String;
	#end

	/**
		Retrieve the mime types available in the clipboard.
	**/
	public static function getMimeTypes():Array<String>
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_clipboard_get_mime_types();
		#else
		return __text != null ? ['text/plain'] : [];
		#end
	}

	/**
		Gets text from the clipboard.
	**/
	public static function getText():String
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_clipboard_get_text();
		#else
		return __text;
		#end
	}

	/**
		Whether the clipboard has text or not.
	**/
	public static function hasText():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_clipboard_has_text();
		#else
		return __text != null;
		#end
	}

	/**
		Puts text into the clipboard.
	**/
	public static function setText(text:String):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_clipboard_set_text(text);
		#else
		var success:Bool = true;

		__text = text;

		#if (js && html5)
		success = Application.current.window != null && Application.current.window.__backend.setClipboard(text);
		#end

		onUpdate.dispatch();

		return success;
		#end
	}

	/**
		Get the data from the clipboard for a given mime type.
	**/
	public static function getData(mimeType:String):Bytes
	{
		#if (lime_cffi && !macro)
		final bytes:Bytes = Bytes.alloc(0);

		if (NativeCFFI.lime_clipboard_get_data(mimeType, bytes))
		{
			return bytes;
		}
		#else
		if (hasData(mimeType))
		{
			return Bytes.ofString(__text);
		}
		#end

		return null;
	}

	/**
		Whether there is data in the clipboard for the provided mime type.
	**/
	public static function hasData(mimeType:String):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_clipboard_has_data(mimeType);
		#else
		return mimeType == 'text/plain' && __text != null;
		#end
	}

	/**
		Offer clipboard data to the OS.
	**/
	public static function setData(mimeTypes:Array<String>, callback:String->Bytes):Bool
	{
		if (callback == null || mimeTypes == null || mimeTypes.length == 0)
		{
			return false;
		}

		function clipboardDataCallback(mimeType:String):Bytes
		{
			try
			{
				return callback(mimeType);
			}
			catch (e:Dynamic) {}

			return null;
		}

		#if (lime_cffi && !macro)
		return NativeCFFI.lime_clipboard_set_data(mimeTypes, clipboardDataCallback);
		#else
		if (mimeTypes.contains('text/plain'))
		{
			final bytes:Bytes = clipboardDataCallback('text/plain');

			if (bytes != null)
			{
				return setText(bytes.toString());
			}
		}

		return false;
		#end
	}
}

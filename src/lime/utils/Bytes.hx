package lime.utils;

import haxe.io.Bytes as HaxeBytes;
import haxe.io.BytesData;

import lime._internal.backend.native.NativeCFFI;
import lime._internal.format.Deflate;
import lime._internal.format.GZip;
import lime._internal.format.LZMA;
import lime._internal.format.Zlib;
import lime.app.Future;

#if (js && html5)
import js.html.ProgressEvent;
#if !haxe5
import js.html.TextDecoder;
#end
import js.html.XMLHttpRequest;
import js.html.XMLHttpRequestResponseType;

import lime.app.Promise;
#end

@:access(haxe.io.Bytes)
@:access(lime._internal.backend.native.NativeCFFI)
@:forward()
@:transitive
abstract Bytes(HaxeBytes) from HaxeBytes to HaxeBytes
{
	public function new(length:Int, bytesData:BytesData)
	{
		#if js
		this = new HaxeBytes(bytesData);
		// bytesData may have extra bytes. See https://github.com/HaxeFoundation/haxe/issues/8974
		this.length = length;
		#else
		this = new HaxeBytes(length, bytesData);
		#end
	}

	#if !haxe5
	public function toString():String
	{
		#if (js && html5)
		var decoder = new TextDecoder("utf-8");

		var input = new UInt8Array(this.b.buffer, this.b.byteOffset, this.length);

		return decoder.decode(input);
		#else
		return this.getString(0, this.length);
		#end
	}
	#end

	public static function alloc(length:Int):Bytes
	{
		return HaxeBytes.alloc(length);
	}

	public function compress(algorithm:CompressionAlgorithm):Bytes
	{
		switch (algorithm)
		{
			case DEFLATE:
				return Deflate.compress(this);

			case GZIP:
				return GZip.compress(this);

			case LZMA:
				return LZMA.compress(this);

			case ZLIB:
				return Zlib.compress(this);

			default:
				return null;
		}
	}

	public function decompress(algorithm:CompressionAlgorithm):Bytes
	{
		switch (algorithm)
		{
			case DEFLATE:
				return Deflate.decompress(this);

			case GZIP:
				return GZip.decompress(this);

			case LZMA:
				return LZMA.decompress(this);

			case ZLIB:
				return Zlib.decompress(this);

			default:
				return null;
		}
	}

	public static inline function fastGet(b:BytesData, pos:Int):Int
	{
		return HaxeBytes.fastGet(b, pos);
	}

	public static function fromBytes(bytes:haxe.io.Bytes):Bytes
	{
		if (bytes == null)
			return null;

		return new Bytes(bytes.length, bytes.getData());
	}

	public static function fromFile(path:String):Bytes
	{
		#if (sys && lime_cffi && !macro)
		var bytes = Bytes.alloc(0);

		if (NativeCFFI.lime_bytes_read_file(path, bytes) > 0)
		{
			return bytes;
		}
		#end

		return null;
	}

	public static function toFile(path:String, bytes:Bytes):Void
	{
		#if (sys && lime_cffi && !macro)
		NativeCFFI.lime_bytes_write_file(path, bytes);
		#end
	}

	public static function loadFromBytes(bytes:haxe.io.Bytes):Future<Bytes>
	{
		#if (js && html5)
		return Future.withValue(fromBytes(bytes));
		#else
		return Future.ofWork(fromBytes.bind(bytes));
		#end
	}

	public static function loadFromFile(path:String):Future<Bytes>
	{
		#if (js && html5)
		var promise:Promise<Bytes> = new Promise<Bytes>();

		var xhr:XMLHttpRequest = new XMLHttpRequest();

		xhr.open("GET", path, true);

		xhr.responseType = XMLHttpRequestResponseType.ARRAYBUFFER;

		xhr.onprogress = function(e:ProgressEvent):Void
		{
			promise.progress(Std.int(e.loaded), Std.int(e.total));
		}

		xhr.onload = function(_):Void
		{
			if (xhr.status >= 200 && xhr.status < 400)
			{
				promise.complete(Bytes.ofData(xhr.response));
			}
			else
			{
				promise.error(xhr.status);
			}
		}

		xhr.onerror = function(_):Void
		{
			promise.error(xhr.status);
		}

		xhr.send();

		return promise.future;
		#else
		return Future.ofWork(fromFile.bind(path));
		#end
	}

	public static function ofData(b:BytesData):Bytes
	{
		var bytes = HaxeBytes.ofData(b);
		return new Bytes(bytes.length, bytes.getData());
	}

	public static function ofString(s:String):Bytes
	{
		var bytes = HaxeBytes.ofString(s);
		return new Bytes(bytes.length, bytes.getData());
	}
}

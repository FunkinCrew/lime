package lime.system.hidapi;

#if (!lime_doc_gen || lime_hidapi)
import lime._internal.backend.native.NativeCFFI;
import lime.system.CFFIPointer;
import lime.utils.Bytes;

@:access(lime._internal.backend.native.NativeCFFI)
@:forward
abstract HIDDevice(CFFIPointer) from CFFIPointer to CFFIPointer
{
	public static function open(vendor_id:Int, product_id:Int, serial_number:String = null):HIDDevice
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_open(vendor_id, product_id, serial_number);
		#else
		return null;
		#end
	}

	public static function open_path(path:String):HIDDevice
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_open_path(path);
		#else
		return null;
		#end
	}

	public function write(bytes:Bytes):Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_write(this, bytes);
		#else
		return -1;
		#end
	}

	public function read_timeout(bytes:Bytes, milliseconds:Int):Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_read_timeout(this, bytes, milliseconds);
		#else
		return -1;
		#end
	}

	public function read(bytes:Bytes):Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_read(this, bytes);
		#else
		return -1;
		#end
	}

	public function set_nonblocking(nonblock:Int):Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_set_nonblocking(this, nonblock);
		#else
		return -1;
		#end
	}

	public function send_feature_report(bytes:Bytes):Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_send_feature_report(this, bytes);
		#else
		return -1;
		#end
	}

	public function get_feature_report(bytes:Bytes):Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_get_feature_report(this, bytes);
		#else
		return -1;
		#end
	}

	public function get_input_report(bytes:Bytes):Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_get_input_report(this, bytes);
		#else
		return -1;
		#end
	}

	public function close():Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_close(this);
		#else
		return -1;
		#end
	}

	public function get_manufacturer_string():String
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_get_manufacturer_string(this);
		#else
		return null;
		#end
	}

	public function get_product_string():String
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_get_product_string(this);
		#else
		return null;
		#end
	}

	public function get_serial_number_string():String
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_get_serial_number_string(this);
		#else
		return null;
		#end
	}

	public function get_indexed_string(string_index:Int):String
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_get_indexed_string(this, string_index);
		#else
		return null;
		#end
	}

	public function get_device_info():HIDDeviceInfo
	{
		#if (lime_cffi && !macro && lime_hidapi)
		final info:Dynamic = NativeCFFI.lime_hid_get_device_info(this);

		if (info != null)
		{
			final dev:HIDDeviceInfo = new HIDDeviceInfo();
			dev.path = info.path;
			dev.vendorId = info.vendorId;
			dev.productId = info.productId;
			dev.serialNumber = info.serialNumber;
			dev.releaseNumber = info.releaseNumber;
			dev.manufacturer = info.manufacturer;
			dev.product = info.product;
			dev.usagePage = info.usagePage;
			dev.usage = info.usage;
			dev.interfaceNumber = info.interfaceNumber;
			dev.interfaceClass = info.interfaceClass;
			dev.interfaceSubclass = info.interfaceSubclass;
			dev.interfaceProtocol = info.interfaceProtocol;
			dev.busType = info.busType;
			return dev;
		}
		#end

		return null;
	}

	public function get_report_descriptor(bytes:Bytes):Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_get_report_descriptor(this, bytes);
		#else
		return -1;
		#end
	}

	@:noCompletion @:op(A == B) private static inline function equalsPointer(a:HIDDevice, b:HIDDevice):Bool
	{
		return a.get() == b.get();
	}

	@:noCompletion @:op(A != B) private static inline function notEqualsPointer(a:HIDDevice, b:HIDDevice):Bool
	{
		return a.get() != b.get();
	}
}
#end

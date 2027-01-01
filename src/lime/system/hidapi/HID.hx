package lime.system.hidapi;

import lime._internal.backend.native.NativeCFFI;

@:access(lime._internal.backend.native.NativeCFFI)
class HID
{
	public static function init():Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_init();
		#else
		return -1;
		#end
	}

	public static function exit():Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_exit();
		#else
		return -1;
		#end
	}

	public static function ble_scan(active:Bool):Void
	{
		#if (lime_cffi && !macro && lime_hidapi)
		NativeCFFI.lime_hid_ble_scan(active);
		#end
	}

	public static function device_change_count():Int
	{
		#if (lime_cffi && !macro && lime_hidapi)
		return NativeCFFI.lime_hid_device_change_count();
		#else
		return -1;
		#end
	}

	public static function enumerate(vendor_id:Int, product_id:Int):Array<HIDDeviceInfo>
	{
		#if (lime_cffi && !macro && lime_hidapi)
		final devs:Array<Dynamic> = NativeCFFI.lime_hid_enumerate(vendor_id, product_id);

		if (devs != null)
		{
			final result:Array<HIDDeviceInfo> = [];

			for (info in devs)
			{
				result.push(HIDDeviceInfo.fromDynamic(info));
			}

			return result;
		}
		#end

		return null;
	}
}

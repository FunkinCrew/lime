#include <SDL3/SDL.h>
#include <system/CFFIPointer.h>
#include <utils/Bytes.h>

namespace lime
{

	value alloc_hid_device_info(SDL_hid_device_info *info)
	{
		value dev = alloc_empty_object();
		alloc_field(dev, val_id("path"), info->path ? alloc_string(info->path) : alloc_null());
		alloc_field(dev, val_id("vendorId"), alloc_int(info->vendor_id));
		alloc_field(dev, val_id("productId"), alloc_int(info->product_id));
		alloc_field(dev, val_id("serialNumber"), info->serial_number ? alloc_wstring(info->serial_number) : alloc_null());
		alloc_field(dev, val_id("releaseNumber"), alloc_int(info->release_number));
		alloc_field(dev, val_id("manufacturer"), info->manufacturer_string ? alloc_wstring(info->manufacturer_string) : alloc_null());
		alloc_field(dev, val_id("product"), info->product_string ? alloc_wstring(info->product_string) : alloc_null());
		alloc_field(dev, val_id("usagePage"), alloc_int(info->usage_page));
		alloc_field(dev, val_id("usage"), alloc_int(info->usage));
		alloc_field(dev, val_id("interfaceNumber"), alloc_int(info->interface_number));
		alloc_field(dev, val_id("interfaceClass"), alloc_int(info->interface_class));
		alloc_field(dev, val_id("interfaceSubclass"), alloc_int(info->interface_subclass));
		alloc_field(dev, val_id("interfaceProtocol"), alloc_int(info->interface_protocol));
		alloc_field(dev, val_id("busType"), alloc_int(info->bus_type));
		return dev;
	}

	int lime_hid_init()
	{
		return SDL_hid_init();
	}

	int lime_hid_exit()
	{
		return SDL_hid_exit();
	}

	void lime_hid_ble_scan(bool active)
	{
		SDL_hid_ble_scan(active);
	}

	int lime_hid_device_change_count()
	{
		return SDL_hid_device_change_count();
	}

	value lime_hid_enumerate(int vendor_id, int product_id)
	{
		SDL_hid_device_info *devs = SDL_hid_enumerate(vendor_id, product_id);

		if (!devs)
		{
			return alloc_null();
		}

		value result = alloc_array(0);

		for (SDL_hid_device_info *info = devs; info; info = info->next)
		{
			val_array_push(result, alloc_hid_device_info(info));
		}

		SDL_hid_free_enumeration(devs);

		return result;
	}

	void gc_hid_device(value handle)
	{
		SDL_hid_device *device = (SDL_hid_device *)val_data(handle);

		if (device)
		{
			SDL_hid_close(device);
		}
	}

	value lime_hid_open(int vendor_id, int product_id, value serial_number)
	{
		SDL_hid_device *device = SDL_hid_open(vendor_id, product_id, !val_is_null(serial_number) ? val_wstring(serial_number) : NULL);

		if (device)
		{
			return CFFIPointer(device, gc_hid_device);
		}

		return alloc_null();
	}

	value lime_hid_open_path(value path)
	{
		SDL_hid_device *device = SDL_hid_open_path(val_string(path));

		if (device)
		{
			return CFFIPointer(device, gc_hid_device);
		}

		return alloc_null();
	}

	int lime_hid_write(value dev, value bytes)
	{
		Bytes data(bytes);

		return SDL_hid_write((SDL_hid_device *)val_data(dev), data.b, data.length);
	}

	int lime_hid_read_timeout(value dev, value bytes, int milliseconds)
	{
		Bytes data(bytes);

		return SDL_hid_read_timeout((SDL_hid_device *)val_data(dev), data.b, data.length, milliseconds);
	}

	int lime_hid_read(value dev, value bytes)
	{
		Bytes data(bytes);

		return SDL_hid_read((SDL_hid_device *)val_data(dev), data.b, data.length);
	}

	int lime_hid_set_nonblocking(value dev, int nonblock)
	{
		return SDL_hid_set_nonblocking((SDL_hid_device *)val_data(dev), nonblock);
	}

	int lime_hid_send_feature_report(value dev, value bytes)
	{
		Bytes data(bytes);

		return SDL_hid_send_feature_report((SDL_hid_device *)val_data(dev), data.b, data.length);
	}

	int lime_hid_get_feature_report(value dev, value bytes)
	{
		Bytes data(bytes);

		return SDL_hid_get_feature_report((SDL_hid_device *)val_data(dev), data.b, data.length);
	}

	int lime_hid_get_input_report(value dev, value bytes)
	{
		Bytes data(bytes);

		return SDL_hid_get_input_report((SDL_hid_device *)val_data(dev), data.b, data.length);
	}

	int lime_hid_close(value dev)
	{
		SDL_hid_device *device = (SDL_hid_device *)val_data(dev);

		if (device)
		{
			int result = SDL_hid_close(device);

			free_abstract(dev);

			return result;
		}

		return -1;
	}

	value lime_hid_get_manufacturer_string(value dev)
	{
		wchar_t buffer[256] = {0};

		if (SDL_hid_get_manufacturer_string((SDL_hid_device *)val_data(dev), buffer, 255) >= 0)
		{
			return alloc_wstring(buffer);
		}

		return alloc_null();
	}

	value lime_hid_get_product_string(value dev)
	{
		wchar_t buffer[256] = {0};

		if (SDL_hid_get_product_string((SDL_hid_device *)val_data(dev), buffer, 255) >= 0)
		{
			return alloc_wstring(buffer);
		}

		return alloc_null();
	}

	value lime_hid_get_serial_number_string(value dev)
	{
		wchar_t buffer[256] = {0};

		if (SDL_hid_get_serial_number_string((SDL_hid_device *)val_data(dev), buffer, 255) >= 0)
		{
			return alloc_wstring(buffer);
		}

		return alloc_null();
	}

	value lime_hid_get_indexed_string(value dev, int string_index)
	{
		wchar_t buffer[256] = {0};

		if (SDL_hid_get_indexed_string((SDL_hid_device *)val_data(dev), string_index, buffer, 255) >= 0)
		{
			return alloc_wstring(buffer);
		}

		return alloc_null();
	}

	value lime_hid_get_device_info(value dev)
	{
		SDL_hid_device_info *info = SDL_hid_get_device_info((SDL_hid_device *)val_data(dev));

		if (info)
		{
			return alloc_hid_device_info(info);
		}

		return alloc_null();
	}

	int lime_hid_get_report_descriptor(value dev, value buffer)
	{
		Bytes buf(buffer);

		return SDL_hid_get_report_descriptor((SDL_hid_device *)val_data(dev), buf.b, buf.length);
	}

	DEFINE_PRIME0(lime_hid_init);
	DEFINE_PRIME0(lime_hid_exit);
	DEFINE_PRIME1v(lime_hid_ble_scan);
	DEFINE_PRIME0(lime_hid_device_change_count);
	DEFINE_PRIME2(lime_hid_enumerate);
	DEFINE_PRIME3(lime_hid_open);
	DEFINE_PRIME1(lime_hid_open_path);
	DEFINE_PRIME2(lime_hid_write);
	DEFINE_PRIME3(lime_hid_read_timeout);
	DEFINE_PRIME2(lime_hid_read);
	DEFINE_PRIME2(lime_hid_set_nonblocking);
	DEFINE_PRIME2(lime_hid_send_feature_report);
	DEFINE_PRIME2(lime_hid_get_feature_report);
	DEFINE_PRIME2(lime_hid_get_input_report);
	DEFINE_PRIME1(lime_hid_close);
	DEFINE_PRIME1(lime_hid_get_manufacturer_string);
	DEFINE_PRIME1(lime_hid_get_product_string);
	DEFINE_PRIME1(lime_hid_get_serial_number_string);
	DEFINE_PRIME2(lime_hid_get_indexed_string);
	DEFINE_PRIME1(lime_hid_get_device_info);
	DEFINE_PRIME2(lime_hid_get_report_descriptor);

} // namespace lime

extern "C" int lime_hid_register_prims()
{
	return 0;
}

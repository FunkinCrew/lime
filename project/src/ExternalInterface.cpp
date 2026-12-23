#ifndef STATIC_LINK
#define IMPLEMENT_API
#endif

#if defined(HX_WINDOWS) || defined(HX_MACOS) || defined(HX_LINUX)
#define NEKO_COMPATIBLE
#endif

#include <app/Application.h>
#include <events/ApplicationEvent.h>
#include <events/ClipboardEvent.h>
#include <events/DropEvent.h>
#include <events/GamepadEvent.h>
#include <events/GestureEvent.h>
#include <events/JoystickEvent.h>
#include <events/KeyEvent.h>
#include <events/MouseEvent.h>
#include <events/OrientationEvent.h>
#include <events/RenderEvent.h>
#include <events/SensorEvent.h>
#include <events/TextEvent.h>
#include <events/TouchEvent.h>
#include <events/WindowEvent.h>
#include <graphics/AnimationDecoder.h>
#include <graphics/AnimationDecoderFrame.h>
#include <graphics/format/BMP.h>
#include <graphics/format/GIF.h>
#include <graphics/format/JPEG.h>
#include <graphics/format/PNG.h>
#include <graphics/format/SVG.h>
#include <graphics/format/WEBP.h>
#include <graphics/ImageBuffer.h>
#include <system/CFFI.h>
#include <system/CFFIPointer.h>
#include <system/Clipboard.h>
#include <system/JNI.h>
#include <system/Sensor.h>
#include <system/System.h>
#include <text/Font.h>
#include <ui/Cursor.h>
#include <ui/FileDialog.h>
#include <ui/Gamepad.h>
#include <ui/Joystick.h>
#include <ui/KeyCode.h>
#include <ui/Touch.h>
#include <ui/Window.h>
#include <utils/Bytes.h>
#include <utils/compress/LZMA.h>
#include <utils/compress/Zlib.h>
#include <utils/File.h>
#include <utils/HaxeResource.h>

#ifdef HX_WINDOWS
#include <codecvt>
#include <locale>
#endif
#include <cstdlib>
#include <cstring>
#include <memory>

namespace lime
{

	void gc_application(value handle)
	{
		Application *application = (Application *)val_data(handle);
		delete application;
	}

	void gc_font(value handle)
	{
		Font *font = (Font *)val_data(handle);
		delete font;
	}

	void gc_window(value handle)
	{
		Window *window = (Window *)val_data(handle);
		delete window;
	}

	void gc_animation_decoder(value handle)
	{
		AnimationDecoder *animationDecoder = (AnimationDecoder *)val_data(handle);
		delete animationDecoder;
	}

	value allocInt64(int64_t val)
	{
		int32_t low = val;
		int32_t high = (val >> 32);

		value int64Value = alloc_empty_object();
		alloc_field(int64Value, val_id("low"), alloc_int(low));
		alloc_field(int64Value, val_id("high"), alloc_int(high));
		return int64Value;
	}

	value lime_application_create()
	{
		Application *application = new Application();
		return CFFIPointer(application, gc_application);
	}

	void lime_application_event_manager_register(value callback, value eventObject)
	{
		ApplicationEvent::callback = new AutoGCRoot(callback);
		ApplicationEvent::eventObject = new AutoGCRoot(eventObject);
	}

	int lime_application_alert(value application, int type, HxString message, HxString title, value buttons)
	{
		Application *app = (Application *)val_data(application);

		std::vector<const char *> targetButtons;

		if (buttons)
		{
			int buttonCount = val_array_size(buttons);

			targetButtons.reserve(buttonCount);

			for (int i = 0; i < buttonCount; i++)
			{
				targetButtons.push_back(val_string(val_array_i(buttons, i)));
			}
		}

		return app->Alert(type, hxs_utf8(message, nullptr), hxs_utf8(title, nullptr), targetButtons.data(), targetButtons.size());
	}

	int lime_application_exec(value application)
	{
		Application *app = (Application *)val_data(application);
		return app->Exec();
	}

	void lime_application_init(value application)
	{
		Application *app = (Application *)val_data(application);
		app->Init();
	}

	int lime_application_quit(value application)
	{
		Application *app = (Application *)val_data(application);
		return app->Quit();
	}

	void lime_application_set_frame_rate(value application, double frameRate)
	{
		Application *app = (Application *)val_data(application);
		app->SetFrameRate(frameRate);
	}

	bool lime_application_update(value application)
	{
		Application *app = (Application *)val_data(application);
		return app->Update();
	}

	double lime_bytes_get_data_pointer(value bytes)
	{
		if (val_is_null(bytes))
			return 0;

		Bytes data(bytes);

		return (uintptr_t)data.b;
	}

	double lime_bytes_get_data_pointer_offset(value bytes, int offset)
	{
		if (val_is_null(bytes))
			return 0;

		Bytes data(bytes);

		return (uintptr_t)data.b + offset;
	}

	void lime_haxe_resource_init(value listNames, value getBytes)
	{
		HaxeResource::Init(val_is_null(listNames) ? NULL : new AutoGCRoot(listNames), val_is_null(getBytes) ? NULL : new AutoGCRoot(getBytes));
	}

	int lime_bytes_read_file(HxString path, value bytes)
	{
		File file(hxs_utf8(path, nullptr), "rb");

		if (!file.handle)
		{
			return 0;
		}

		file.Seek(0, SEEK_END);

		int size = (int)file.Tell();

		file.Seek(0, SEEK_SET);

		if (size <= 0)
		{
			file.Close();

			return 0;
		}

		Bytes data(bytes);

		data.Resize(size);

		int bytesRead = (int)file.Read(data.b, data.length);

		file.Close();

		return bytesRead;
	}

	void lime_bytes_write_file(HxString path, value bytes)
	{
		File file(hxs_utf8(path, nullptr), "wb");

		if (file.handle)
		{
			Bytes data(bytes);

			if (data.length > 0)
			{
				file.Write(data.b, data.length);

				file.Flush();
			}

			file.Close();
		}
	}

	double lime_cffi_get_native_pointer(value handle)
	{
		return (uintptr_t)val_data(handle);
	}

	void lime_clipboard_event_manager_register(value callback, value eventObject)
	{
		ClipboardEvent::callback = new AutoGCRoot(callback);
		ClipboardEvent::eventObject = new AutoGCRoot(eventObject);
	}

	value lime_clipboard_get_text()
	{
		if (Clipboard::HasText())
		{
			char *text = Clipboard::GetText();

			if (text)
			{
				value result = alloc_string(text);
				free(text);
				return result;
			}
		}

		return alloc_null();
	}

	void lime_clipboard_set_text(HxString text)
	{
		Clipboard::SetText(hxs_utf8(text, nullptr));
	}

	double lime_data_pointer_offset(double pointer, int offset)
	{
		return (uintptr_t)pointer + offset;
	}

	bool lime_deflate_compress(value buffer, value bytes)
	{
		Bytes data(buffer);

		Bytes result(bytes);

		return Zlib::Compress(DEFLATE, &data, &result);
	}

	bool lime_deflate_decompress(value buffer, value bytes)
	{
		Bytes data(buffer);

		Bytes result(bytes);

		return Zlib::Decompress(DEFLATE, &data, &result);
	}

	void lime_drop_event_manager_register(value callback, value eventObject)
	{
		DropEvent::callback = new AutoGCRoot(callback);
		DropEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_file_dialog_open_directory(value window, HxString title, value callback, HxString defaultPath, bool allowMultiple)
	{
		Window *targetWindow = window ? (Window *)val_data(window) : nullptr;
		const char *targetTitle = hxs_utf8(title, nullptr);
		AutoGCRoot *targetCallback = new AutoGCRoot(callback);
		const char *targetDefaultPath = hxs_utf8(defaultPath, nullptr);

		FileDialog::OpenDirectory(
			targetWindow, targetTitle,
			[targetCallback](const char *const *filelist, int filecount, int filter) {
				if (targetCallback)
				{
					value files = alloc_array(filecount);

					for (int i = 0; i < filecount; i++)
					{
						val_array_set_i(files, i, alloc_string(filelist[i]));
					}

					val_call1(targetCallback->get(), files);

					delete targetCallback;
				}
			},
			targetDefaultPath, allowMultiple);
	}

	void lime_file_dialog_open_file(value window, HxString title, value callback, value names, value patterns, int filterCount, HxString defaultPath, bool allowMultiple)
	{
		Window *targetWindow = window ? (Window *)val_data(window) : nullptr;
		const char *targetTitle = hxs_utf8(title, nullptr);
		AutoGCRoot *targetCallback = new AutoGCRoot(callback);
		const char *targetDefaultPath = hxs_utf8(defaultPath, nullptr);

		int targetCount = 0;

		std::vector<const char *> targetNames;

		std::vector<const char *> targetPatterns;

		if (names && patterns)
		{
			targetNames.reserve(filterCount);
			targetPatterns.reserve(filterCount);

			for (int i = 0; i < filterCount; i++)
			{
				targetNames.push_back(val_string(val_array_i(names, i)));
				targetPatterns.push_back(val_string(val_array_i(patterns, i)));
				targetCount++;
			}
		}

		FileDialog::OpenFile(
			targetWindow, targetTitle,
			[targetCallback](const char *const *filelist, int filecount, int filter) {
				if (targetCallback)
				{
					value files = alloc_array(filecount);

					for (int i = 0; i < filecount; i++)
					{
						val_array_set_i(files, i, alloc_string(filelist[i]));
					}

					val_call2(targetCallback->get(), files, alloc_int(filter));

					delete targetCallback;
				}
			},
			targetNames.data(), targetPatterns.data(), targetCount, targetDefaultPath, allowMultiple);
	}

	void lime_file_dialog_save_file(value window, HxString title, value callback, value names, value patterns, int filterCount, HxString defaultPath)
	{
		Window *targetWindow = window ? (Window *)val_data(window) : nullptr;
		const char *targetTitle = hxs_utf8(title, nullptr);
		AutoGCRoot *targetCallback = new AutoGCRoot(callback);
		const char *targetDefaultPath = hxs_utf8(defaultPath, nullptr);

		int targetCount = 0;

		std::vector<const char *> targetNames;

		std::vector<const char *> targetPatterns;

		if (names && patterns)
		{
			targetNames.reserve(filterCount);
			targetPatterns.reserve(filterCount);

			for (int i = 0; i < filterCount; i++)
			{
				targetNames.push_back(val_string(val_array_i(names, i)));
				targetPatterns.push_back(val_string(val_array_i(patterns, i)));
				targetCount++;
			}
		}

		FileDialog::SaveFile(
			targetWindow, targetTitle,
			[targetCallback](const char *const *filelist, int filecount, int filter) {
				if (targetCallback)
				{
					val_call2(targetCallback->get(), (filelist && filelist[0]) ? alloc_string(filelist[0]) : alloc_null(), alloc_int(filter));

					delete targetCallback;
				}
			},
			targetNames.data(), targetPatterns.data(), targetCount, targetDefaultPath);
	}

	int lime_font_get_ascender(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetAscender();
	}

	int lime_font_get_descender(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetDescender();
	}

	value lime_font_get_family_name(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		wchar_t *name = font->GetFamilyName();
		value result = alloc_wstring(name);
		delete name;
		return result;
	}

	int lime_font_get_glyph_index(value fontHandle, HxString character)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetGlyphIndex(hxs_utf8(character, nullptr));
	}

	value lime_font_get_glyph_indices(value fontHandle, HxString characters)
	{
		Font *font = (Font *)val_data(fontHandle);
		return (value)font->GetGlyphIndices(hxs_utf8(characters, nullptr));
	}

	value lime_font_get_glyph_metrics(value fontHandle, int index)
	{
		Font *font = (Font *)val_data(fontHandle);
		return (value)font->GetGlyphMetrics(index);
	}

	value lime_font_get_glyph_kerning(value fontHandle, int leftIndex, int rightIndex)
	{
		Font *font = (Font *)val_data(fontHandle);
		return (value)font->GetKerning(leftIndex, rightIndex);
	}

	int lime_font_get_height(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetHeight();
	}

	int lime_font_get_num_glyphs(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetNumGlyphs();
	}

	int lime_font_get_underline_position(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetUnderlinePosition();
	}

	int lime_font_get_underline_thickness(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetUnderlineThickness();
	}

	int lime_font_get_strikethrough_position(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetStrikethroughPosition();
	}

	int lime_font_get_strikethrough_thickness(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetStrikethroughThickness();
	}

	int lime_font_get_units_per_em(value fontHandle)
	{
		Font *font = (Font *)val_data(fontHandle);
		return font->GetUnitsPerEM();
	}

	value lime_font_load_bytes(value data)
	{
		Bytes bytes(data);

		File *file = new File(&bytes, true);

		if (file->handle)
		{
			Font *font = new Font(file, 0);

			if (font)
			{
				if (font->face)
				{
					return CFFIPointer(font, gc_font);
				}
				else
				{
					delete font;
				}
			}
		}
		else
		{
			file->Close();

			delete file;
		}

		return alloc_null();
	}

	value lime_font_load_file(value data)
	{
		File *file = new File(val_string(data), "rb");

		if (file->handle)
		{
			Font *font = new Font(file, 0);

			if (font)
			{
				if (font->face)
				{
					return CFFIPointer(font, gc_font);
				}
				else
				{
					delete font;
				}
			}
		}
		else
		{
			file->Close();

			delete file;
		}

		return alloc_null();
	}

	int lime_font_render_glyph(value fontHandle, int index, value data, int flags)
	{
		Font *font = (Font *)val_data(fontHandle);

		Bytes bytes(data);

		return font->RenderGlyph(index, &bytes, 0, flags);
	}

	int lime_font_render_glyphs(value fontHandle, value indices, value data, int flags)
	{
		Font *font = (Font *)val_data(fontHandle);

		Bytes bytes(data);

		std::vector<int> _indices;

		for (int i = 0; i < val_array_size(indices); i++)
		{
			_indices.push_back(val_int(val_array_i(indices, i)));
		}

		return font->RenderGlyphs(_indices.data(), _indices.size(), &bytes, flags);
	}

	void lime_font_set_size(value fontHandle, int size)
	{
		Font *font = (Font *)val_data(fontHandle);
		font->SetSize(size);
	}

	void lime_font_initialize_library()
	{
		Font::InitializeLibrary();
	}

	void lime_font_shutdown_library()
	{
		Font::ShutdownLibrary();
	}

	void lime_gamepad_add_mappings(value mappings)
	{
		int length = val_array_size(mappings);

		for (int i = 0; i < length; i++)
		{
			Gamepad::AddMapping(val_string(val_array_i(mappings, i)));
		}
	}

	void lime_gamepad_event_manager_register(value callback, value eventObject)
	{
		GamepadEvent::callback = new AutoGCRoot(callback);
		GamepadEvent::eventObject = new AutoGCRoot(eventObject);
	}

	value lime_gamepad_get_device_guid(int id)
	{
		char *guid = Gamepad::GetDeviceGUID(id);

		if (guid)
		{
			value result = alloc_string(guid);
			delete guid;
			return result;
		}
		else
		{
			return alloc_null();
		}
	}

	value lime_gamepad_get_device_name(int id)
	{
		const char *name = Gamepad::GetDeviceName(id);
		return name ? alloc_string(name) : alloc_null();
	}

	int lime_gamepad_get_device_type(int id)
	{
		return Gamepad::GetDeviceType(id);
	}

	int lime_gamepad_get_button_label(int id, int button)
	{
		return Gamepad::GetButtonLabel(id, button);
	}

	value lime_gamepad_get_power_info(int id)
	{
		return Gamepad::GetPowerInfo(id);
	}

	bool lime_gamepad_has_rumble(int id)
	{
		return Gamepad::HasRumble(id);
	}

	bool lime_gamepad_rumble(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration)
	{
		return Gamepad::Rumble(id, lowFrequencyRumble, highFrequencyRumble, duration);
	}

	bool lime_gamepad_has_rumble_triggers(int id)
	{
		return Gamepad::HasRumbleTriggers(id);
	}

	bool lime_gamepad_rumble_triggers(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration)
	{
		return Gamepad::RumbleTriggers(id, lowFrequencyRumble, highFrequencyRumble, duration);
	}

	bool lime_gamepad_has_rgb_led(int id)
	{
		return Gamepad::HasRGBLED(id);
	}

	bool lime_gamepad_has_mono_led(int id)
	{
		return Gamepad::HasMonoLED(id);
	}

	bool lime_gamepad_set_led(int id, int red, int green, int blue)
	{
		return Gamepad::SetLED(id, red, green, blue);
	}

	bool lime_gamepad_has_sensor(int id, int type)
	{
		return Gamepad::HasSensor(id, type);
	}

	bool lime_gamepad_set_sensor_enabled(int id, int type, bool enabled)
	{
		return Gamepad::SetSensorEnabled(id, type, enabled);
	}

	bool lime_gamepad_is_sensor_enabled(int id, int type)
	{
		return Gamepad::IsSensorEnabled(id, type);
	}

	double lime_gamepad_get_sensor_data_rate(int id, int type)
	{
		return Gamepad::GetSensorDataRate(id, type);
	}

	value lime_gamepad_get_sensor_data(int id, int type)
	{
		return Gamepad::GetSensorData(id, type);
	}

	bool lime_gzip_compress(value buffer, value bytes)
	{
		Bytes data(buffer);

		Bytes result(bytes);

		return Zlib::Compress(GZIP, &data, &result);
	}

	bool lime_gzip_decompress(value buffer, value bytes)
	{
		Bytes data(buffer);

		Bytes result(bytes);

		return Zlib::Decompress(GZIP, &data, &result);
	}

	bool lime_image_encode(value buffer, int type, int quality, value bytes)
	{
		ImageBuffer imageBuffer(buffer);

		Bytes data(bytes);

		switch (type)
		{
			case 0:
				return PNG::Encode(&imageBuffer, &data);
			case 1:
				return JPEG::Encode(&imageBuffer, &data, quality);
			case 2:
				return BMP::Encode(&imageBuffer, &data);
			case 3:
				return GIF::Encode(&imageBuffer, &data);
			case 4:
				return WEBP::Encode(&imageBuffer, &data, quality);
			default:
				return false;
		}
	}

	bool lime_image_load_bytes(value data, value buffer)
	{
		Bytes bytes(data);

		File file(&bytes, false);

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = PNG::Decode(&file, &imageBuffer) || JPEG::Decode(&file, &imageBuffer) || BMP::Decode(&file, &imageBuffer) || SVG::Decode(&file, &imageBuffer) || GIF::Decode(&file, &imageBuffer) || WEBP::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_image_load_file(value data, value buffer)
	{
		File file(val_string(data), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = PNG::Decode(&file, &imageBuffer) || JPEG::Decode(&file, &imageBuffer) || BMP::Decode(&file, &imageBuffer) || SVG::Decode(&file, &imageBuffer) || GIF::Decode(&file, &imageBuffer) || WEBP::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	double lime_jni_getenv()
	{
#ifdef ANDROID
		return (uintptr_t)JNI::GetEnv();
#else
		return 0;
#endif
	}

	void lime_joystick_event_manager_register(value callback, value eventObject)
	{
		JoystickEvent::callback = new AutoGCRoot(callback);
		JoystickEvent::eventObject = new AutoGCRoot(eventObject);
	}

	value lime_joystick_get_device_guid(int id)
	{
		char *guid = Joystick::GetDeviceGUID(id);

		if (guid)
		{
			value result = alloc_string(guid);
			delete guid;
			return result;
		}
		else
		{
			return alloc_null();
		}
	}

	value lime_joystick_get_device_name(int id)
	{
		const char *name = Joystick::GetDeviceName(id);
		return name ? alloc_string(name) : alloc_null();
	}

	int lime_joystick_get_device_type(int id)
	{
		return Joystick::GetDeviceType(id);
	}

	value lime_joystick_get_power_info(int id)
	{
		return Joystick::GetPowerInfo(id);
	}

	int lime_joystick_get_num_axes(int id)
	{
		return Joystick::GetNumAxes(id);
	}

	int lime_joystick_get_num_buttons(int id)
	{
		return Joystick::GetNumButtons(id);
	}

	int lime_joystick_get_num_hats(int id)
	{
		return Joystick::GetNumHats(id);
	}

	bool lime_joystick_has_rumble(int id)
	{
		return Joystick::HasRumble(id);
	}

	bool lime_joystick_rumble(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration)
	{
		return Joystick::Rumble(id, lowFrequencyRumble, highFrequencyRumble, duration);
	}

	bool lime_joystick_has_rumble_triggers(int id)
	{
		return Joystick::HasRumbleTriggers(id);
	}

	bool lime_joystick_rumble_triggers(int id, double lowFrequencyRumble, double highFrequencyRumble, int duration)
	{
		return Joystick::RumbleTriggers(id, lowFrequencyRumble, highFrequencyRumble, duration);
	}

	bool lime_joystick_has_rgb_led(int id)
	{
		return Joystick::HasRGBLED(id);
	}

	bool lime_joystick_has_mono_led(int id)
	{
		return Joystick::HasMonoLED(id);
	}

	bool lime_joystick_set_led(int id, int red, int green, int blue)
	{
		return Joystick::SetLED(id, red, green, blue);
	}

	bool lime_joystick_has_sensor(int id, int type)
	{
		return Joystick::HasSensor(id, type);
	}

	bool lime_joystick_set_sensor_enabled(int id, int type, bool enabled)
	{
		return Joystick::SetSensorEnabled(id, type, enabled);
	}

	bool lime_joystick_is_sensor_enabled(int id, int type)
	{
		return Joystick::IsSensorEnabled(id, type);
	}

	double lime_joystick_get_sensor_data_rate(int id, int type)
	{
		return Joystick::GetSensorDataRate(id, type);
	}

	value lime_joystick_get_sensor_data(int id, int type)
	{
		return Joystick::GetSensorData(id, type);
	}

	int lime_key_code_from_scan_code(int scanCode)
	{
		return KeyCode::FromScanCode(scanCode);
	}

	int lime_key_code_to_scan_code(int keyCode)
	{
		return KeyCode::ToScanCode(keyCode);
	}

	void lime_key_event_manager_register(value callback, value eventObject)
	{
		KeyEvent::callback = new AutoGCRoot(callback);
		KeyEvent::eventObject = new AutoGCRoot(eventObject);
	}

	bool lime_lzma_compress(value buffer, value bytes)
	{
		Bytes data(buffer);

		Bytes result(bytes);

		return LZMA::Compress(&data, &result);
	}

	bool lime_lzma_decompress(value buffer, value bytes)
	{
		Bytes data(buffer);

		Bytes result(bytes);

		return LZMA::Decompress(&data, &result);
	}

	void lime_mouse_event_manager_register(value callback, value eventObject)
	{
		MouseEvent::callback = new AutoGCRoot(callback);
		MouseEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_orientation_event_manager_register(value callback, value eventObject)
	{
		OrientationEvent::callback = new AutoGCRoot(callback);
		OrientationEvent::eventObject = new AutoGCRoot(eventObject);
	}

	bool lime_png_decode_bytes(value data, value buffer)
	{
		Bytes bytes(data);

		File file(&bytes, false);

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = PNG::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_png_decode_file(HxString path, value buffer)
	{
		File file(hxs_utf8(path, nullptr), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = PNG::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_jpeg_decode_bytes(value data, value buffer)
	{
		Bytes bytes(data);

		File file(&bytes, false);

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = JPEG::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_jpeg_decode_file(HxString path, value buffer)
	{
		File file(hxs_utf8(path, nullptr), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = JPEG::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_bmp_decode_bytes(value data, value buffer)
	{
		Bytes bytes(data);

		File file(&bytes, false);

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = BMP::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_bmp_decode_file(HxString path, value buffer)
	{
		File file(hxs_utf8(path, nullptr), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = BMP::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_svg_decode_bytes(value data, value buffer)
	{
		Bytes bytes(data);

		File file(&bytes, false);

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = SVG::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_svg_decode_file(HxString path, value buffer)
	{
		File file(hxs_utf8(path, nullptr), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = SVG::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_svg_decode_sized_bytes(value data, int width, int height, value buffer)
	{
		Bytes bytes(data);

		File file(&bytes, false);

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = SVG::DecodeSized(&file, width, height, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_svg_decode_sized_file(HxString path, int width, int height, value buffer)
	{
		File file(hxs_utf8(path, nullptr), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = SVG::DecodeSized(&file, width, height, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_gif_decode_bytes(value data, value buffer)
	{
		Bytes bytes(data);

		File file(&bytes, false);

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = GIF::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_gif_decode_file(HxString path, value buffer)
	{
		File file(hxs_utf8(path, nullptr), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = GIF::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_webp_decode_bytes(value data, value buffer)
	{
		Bytes bytes(data);

		File file(&bytes, false);

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = WEBP::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	bool lime_webp_decode_file(HxString path, value buffer)
	{
		File file(hxs_utf8(path, nullptr), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = WEBP::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	void lime_render_event_manager_register(value callback, value eventObject)
	{
		RenderEvent::callback = new AutoGCRoot(callback);
		RenderEvent::eventObject = new AutoGCRoot(eventObject);
	}

	bool lime_system_get_allow_screen_timeout()
	{
		return System::GetAllowScreenTimeout();
	}

	value lime_system_get_device_model()
	{
#if defined(HX_WINDOWS) || defined(IPHONE)
		char *model = System::GetDeviceModel();

		if (model)
		{
			value result = alloc_string(model);
			free(model);
			return result;
		}
#endif

		return alloc_null();
	}

	value lime_system_get_device_vendor()
	{
#if defined(HX_WINDOWS) || defined(IPHONE)
		char *vendor = System::GetDeviceVendor();

		if (vendor)
		{
			value result = alloc_string(vendor);
			free(vendor);
			return result;
		}
#endif

		return alloc_null();
	}

	value lime_system_get_directory(int type, HxString company, HxString title)
	{
		char *path = System::GetDirectory((SystemDirectory)type, hxs_utf8(company, nullptr), hxs_utf8(title, nullptr));

		if (path)
		{
			value result = alloc_string(path);
			free(path);
			return result;
		}
		else
		{
			return alloc_null();
		}
	}

	value lime_system_get_display(int id)
	{
		return (value)System::GetDisplay(id);
	}

	int lime_system_get_num_displays()
	{
		return System::GetNumDisplays();
	}

	value lime_system_get_platform_label()
	{
#if defined(HX_WINDOWS) || defined(IPHONE)
		char *label = System::GetPlatformLabel();

		if (label)
		{
			value result = alloc_string(label);
			free(label);
			return result;
		}
#endif

		return alloc_null();
	}

	value lime_system_get_platform_name()
	{
#if defined(HX_WINDOWS) || defined(IPHONE)
		char *name = System::GetPlatformName();

		if (name)
		{
			value result = alloc_string(name);
			free(name);
			return result;
		}
#endif

		return alloc_null();
	}

	value lime_system_get_platform_version()
	{
#if defined(HX_WINDOWS) || defined(IPHONE)
		char *version = System::GetPlatformVersion();

		if (version)
		{
			value result = alloc_string(version);
			free(version);
			return result;
		}
#endif

		return alloc_null();
	}

	double lime_system_get_timer()
	{
		return System::GetTimer();
	}

	int lime_system_get_theme()
	{
		return System::GetTheme();
	}

	value lime_system_get_power_info()
	{
		return System::GetPowerInfo();
	}

	int lime_system_get_windows_console_mode(int handleType)
	{
#if defined(HX_WINDOWS)
		return System::GetWindowsConsoleMode(handleType);
#else
		return 0;
#endif
	}

	void lime_system_open_file(HxString path)
	{
		System::OpenFile(path.c_str());
	}

	void lime_system_open_url(HxString url, HxString target)
	{
		System::OpenURL(url.c_str(), target.c_str());
	}

	bool lime_system_set_allow_screen_timeout(bool allow)
	{
		return System::SetAllowScreenTimeout(allow);
	}

	value lime_system_get_hint(HxString hintKey)
	{
		const char *hint = System::GetHint(hxs_utf8(hintKey, nullptr));

		if (hint)
		{
			return alloc_string(hint);
		}
		else
		{
			return alloc_null();
		}
	}

	void lime_system_set_hint(HxString hintKey, HxString hintValue)
	{
		System::SetHint(hxs_utf8(hintKey, nullptr), hxs_utf8(hintValue, nullptr));
	}

	bool lime_system_set_windows_console_mode(int handleType, int mode)
	{
#if defined(HX_WINDOWS)
		return System::SetWindowsConsoleMode(handleType, mode);
#else
		return false;
#endif
	}

	value lime_system_get_preferred_locales()
	{
		int count = 0;

		SDL_Locale **preferredLocales = SDL_GetPreferredLocales(&count);

		if (preferredLocales)
		{
			value values = alloc_array(count);

			for (int i = 0; i < count; i++)
			{
				if (!preferredLocales[i])
					continue;

				value value = alloc_empty_object();
				alloc_field(value, val_id("language"), alloc_string(preferredLocales[i]->language));
				alloc_field(value, val_id("country"), preferredLocales[i]->country ? alloc_string(preferredLocales[i]->country) : alloc_null());
				val_array_set_i(values, i, value);
			}

			SDL_free(preferredLocales);

			return values;
		}

		return alloc_null();
	}

	void lime_sensor_event_manager_register(value callback, value eventObject)
	{
		SensorEvent::callback = new AutoGCRoot(callback);
		SensorEvent::eventObject = new AutoGCRoot(eventObject);
	}

	value lime_sensor_get_devices()
	{
		return Sensor::GetDevices();
	}

	bool lime_sensor_open(int id)
	{
		return Sensor::Open(id);
	}

	bool lime_sensor_close(int id)
	{
		return Sensor::Close(id);
	}

	value lime_sensor_get_device_name(int id)
	{
		const char *name = Sensor::GetDeviceName(id);

		return name ? alloc_string(name) : alloc_null();
	}

	int lime_sensor_get_device_type(int id)
	{
		return Sensor::GetDeviceType(id);
	}

	void lime_text_event_manager_register(value callback, value eventObject)
	{
		TextEvent::callback = new AutoGCRoot(callback);
		TextEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_touch_event_manager_register(value callback, value eventObject)
	{
		TouchEvent::callback = new AutoGCRoot(callback);
		TouchEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_gesture_event_manager_register(value callback, value eventObject)
	{
		GestureEvent::callback = new AutoGCRoot(callback);
		GestureEvent::eventObject = new AutoGCRoot(eventObject);
	}

	int lime_window_alert(value window, int type, HxString message, HxString title, value buttons)
	{
		Window *targetWindow = (Window *)val_data(window);

		std::vector<const char *> targetButtons;

		if (buttons)
		{
			int buttonCount = val_array_size(buttons);

			targetButtons.reserve(buttonCount);

			for (int i = 0; i < buttonCount; i++)
			{
				targetButtons.push_back(val_string(val_array_i(buttons, i)));
			}
		}

		return targetWindow->Alert(type, hxs_utf8(message, nullptr), hxs_utf8(title, nullptr), targetButtons.data(), targetButtons.size());
	}

	bool lime_window_set_vsync_mode(value window, int mode)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->SetVSyncMode(mode);
	}

	void lime_window_close(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->Close();
	}

	void lime_window_context_flip(value window)
	{
		((Window *)val_data(window))->ContextFlip();
	}

	void lime_window_context_make_current(value window)
	{
		((Window *)val_data(window))->ContextMakeCurrent();
	}

	value lime_window_create(value application, int width, int height, int flags, HxString title)
	{
		Window *window = new Window((Application *)val_data(application), width, height, flags, hxs_utf8(title, nullptr));
		return CFFIPointer(window, gc_window);
	}

	void lime_window_event_manager_register(value callback, value eventObject)
	{
		WindowEvent::callback = new AutoGCRoot(callback);
		WindowEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_window_focus(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->Focus();
	}

	double lime_window_get_handle(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return (uintptr_t)targetWindow->GetHandle();
	}

	double lime_window_get_context(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return (uintptr_t)targetWindow->GetContext();
	}

	int lime_window_get_display(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetDisplay();
	}

	value lime_window_get_display_mode(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		DisplayMode displayMode;
		targetWindow->GetDisplayMode(&displayMode);
		return displayMode.Value();
	}

	int lime_window_get_height(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetHeight();
	}

	int32_t lime_window_get_id(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return (int32_t)targetWindow->GetID();
	}

	bool lime_window_get_mouse_lock(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetMouseLock();
	}

	double lime_window_get_opacity(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return (float)targetWindow->GetOpacity();
	}

	double lime_window_get_scale(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetScale();
	}

	double lime_window_get_display_scale(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetDisplayScale();
	}

	bool lime_window_get_text_input_enabled(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetTextInputEnabled();
	}

	int lime_window_get_width(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetWidth();
	}

	int lime_window_get_x(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetX();
	}

	int lime_window_get_y(value window)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->GetY();
	}

	void lime_window_move(value window, int x, int y)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->Move(x, y);
	}

	void lime_window_read_pixels(value window, value rect, value imageBuffer)
	{
		Window *targetWindow = (Window *)val_data(window);
		ImageBuffer buffer(imageBuffer);
		Rectangle rectangle(rect);
		targetWindow->ReadPixels(&buffer, &rectangle);
	}

	void lime_window_resize(value window, int width, int height)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->Resize(width, height);
	}

	void lime_window_set_minimum_size(value window, int width, int height)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->SetMinimumSize(width, height);
	}

	void lime_window_set_maximum_size(value window, int width, int height)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->SetMaximumSize(width, height);
	}

	bool lime_window_set_borderless(value window, bool borderless)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->SetBorderless(borderless);
	}

	void lime_window_set_cursor(value window, int cursor)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->SetCursor((SystemCursor)cursor);
	}

	void lime_window_set_display_mode(value window, value mode)
	{
		Window *targetWindow = (Window *)val_data(window);
		DisplayMode displayMode(mode);
		targetWindow->SetDisplayMode(&displayMode);
	}

	bool lime_window_set_fullscreen(value window, bool fullscreen)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->SetFullscreen(fullscreen);
	}

	void lime_window_set_icon(value window, value buffer)
	{
		Window *targetWindow = (Window *)val_data(window);
		ImageBuffer imageBuffer(buffer);
		targetWindow->SetIcon(&imageBuffer);
	}

	bool lime_window_set_maximized(value window, bool maximized)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->SetMaximized(maximized);
	}

	bool lime_window_set_minimized(value window, bool minimized)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->SetMinimized(minimized);
	}

	void lime_window_set_mouse_lock(value window, bool mouseLock)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->SetMouseLock(mouseLock);
	}

	void lime_window_set_opacity(value window, double opacity)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->SetOpacity((float)opacity);
	}

	bool lime_window_set_resizable(value window, bool resizable)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->SetResizable(resizable);
	}

	void lime_window_set_text_input_enabled(value window, bool enabled)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->SetTextInputEnabled(enabled);
	}

	void lime_window_set_text_input_rect(value window, value rect)
	{
		Window *targetWindow = (Window *)val_data(window);
		Rectangle _rect = Rectangle(rect);
		targetWindow->SetTextInputRect(&_rect);
	}

	value lime_window_set_title(value window, HxString title)
	{
		Window *targetWindow = (Window *)val_data(window);
		const char *titleUtf8 = hxs_utf8(title, nullptr);
		const char *result = targetWindow->SetTitle(titleUtf8);

		if (result)
		{
			value _result = alloc_string(result);

			if (result != titleUtf8)
			{
				free((char *)result);
			}

			return _result;
		}
		else
		{
			return alloc_null();
		}
	}

	bool lime_window_set_visible(value window, bool visible)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->SetVisible(visible);
	}

	bool lime_window_set_always_on_top(value window, bool alwaysOnTop)
	{
		Window *targetWindow = (Window *)val_data(window);
		return targetWindow->SetAlwaysOnTop(alwaysOnTop);
	}

	void lime_window_warp_mouse(value window, int x, int y)
	{
		Window *targetWindow = (Window *)val_data(window);
		targetWindow->WarpMouse(x, y);
	}

	value lime_animation_decoder_open_file(value data, value type)
	{
		File *file = new File(val_string(data), "rb");

		if (file->handle)
		{
			AnimationDecoder *decoder = new AnimationDecoder();

			if (decoder->Open(file, val_string(type)))
			{
				return CFFIPointer(decoder, gc_animation_decoder);
			}

			delete decoder;
		}
		else
		{
			delete file;
		}

		return alloc_null();
	}

	value lime_animation_decoder_open_bytes(value data, value type)
	{
		Bytes bytes(data);

		File *file = new File(&bytes, true);

		if (file->handle)
		{
			AnimationDecoder *decoder = new AnimationDecoder();

			if (decoder->Open(file, val_string(type)))
			{
				return CFFIPointer(decoder, gc_animation_decoder);
			}

			delete decoder;
		}
		else
		{
			delete file;
		}

		return alloc_null();
	}

	bool lime_animation_decoder_get_frame(value animation_decoder, value frame)
	{
		AnimationDecoder *targetAnimationDecoder = (AnimationDecoder *)val_data(animation_decoder);

		AnimationDecoderFrame decodedFrame(frame);

		return targetAnimationDecoder->GetFrame(decodedFrame.buffer, &decodedFrame.duration);
	}

	int lime_animation_decoder_get_status(value animation_decoder)
	{
		AnimationDecoder *targetAnimationDecoder = (AnimationDecoder *)val_data(animation_decoder);
		return targetAnimationDecoder->GetStatus();
	}

	bool lime_animation_decoder_reset(value animation_decoder)
	{
		AnimationDecoder *targetAnimationDecoder = (AnimationDecoder *)val_data(animation_decoder);
		return targetAnimationDecoder->Reset();
	}

	bool lime_zlib_compress(value buffer, value bytes)
	{
		Bytes data(buffer);

		Bytes result(bytes);

		return Zlib::Compress(ZLIB, &data, &result);
	}

	bool lime_zlib_decompress(value buffer, value bytes)
	{
		Bytes data(buffer);

		Bytes result(bytes);

		return Zlib::Decompress(ZLIB, &data, &result);
	}

	value lime_touch_get_devices()
	{
		return Touch::GetDevices();
	}

	value lime_touch_get_device_name(int id)
	{
		const char *name = Touch::GetDeviceName(id);

		return name ? alloc_string(name) : alloc_null();
	}

	int lime_touch_get_device_type(int id)
	{
		return Touch::GetDeviceType(id);
	}

	DEFINE_PRIME0(lime_application_create);
	DEFINE_PRIME2v(lime_application_event_manager_register);
	DEFINE_PRIME5(lime_application_alert);
	DEFINE_PRIME1(lime_application_exec);
	DEFINE_PRIME1v(lime_application_init);
	DEFINE_PRIME1(lime_application_quit);
	DEFINE_PRIME2v(lime_application_set_frame_rate);
	DEFINE_PRIME1(lime_application_update);
	DEFINE_PRIME1(lime_bytes_get_data_pointer);
	DEFINE_PRIME2(lime_bytes_get_data_pointer_offset);
	DEFINE_PRIME2(lime_bytes_read_file);
	DEFINE_PRIME2v(lime_bytes_write_file);
	DEFINE_PRIME2v(lime_haxe_resource_init);
	DEFINE_PRIME1(lime_cffi_get_native_pointer);
	DEFINE_PRIME2v(lime_clipboard_event_manager_register);
	DEFINE_PRIME0(lime_clipboard_get_text);
	DEFINE_PRIME1v(lime_clipboard_set_text);
	DEFINE_PRIME2(lime_data_pointer_offset);
	DEFINE_PRIME2(lime_deflate_compress);
	DEFINE_PRIME2(lime_deflate_decompress);
	DEFINE_PRIME2v(lime_drop_event_manager_register);
	DEFINE_PRIME5v(lime_file_dialog_open_directory);
	DEFINE_PRIME8v(lime_file_dialog_open_file);
	DEFINE_PRIME7v(lime_file_dialog_save_file);
	DEFINE_PRIME1(lime_font_get_ascender);
	DEFINE_PRIME1(lime_font_get_descender);
	DEFINE_PRIME1(lime_font_get_family_name);
	DEFINE_PRIME2(lime_font_get_glyph_index);
	DEFINE_PRIME2(lime_font_get_glyph_indices);
	DEFINE_PRIME2(lime_font_get_glyph_metrics);
	DEFINE_PRIME3(lime_font_get_glyph_kerning);
	DEFINE_PRIME1(lime_font_get_height);
	DEFINE_PRIME1(lime_font_get_num_glyphs);
	DEFINE_PRIME1(lime_font_get_underline_position);
	DEFINE_PRIME1(lime_font_get_underline_thickness);
	DEFINE_PRIME1(lime_font_get_strikethrough_position);
	DEFINE_PRIME1(lime_font_get_strikethrough_thickness);
	DEFINE_PRIME1(lime_font_get_units_per_em);
	DEFINE_PRIME1(lime_font_load_bytes);
	DEFINE_PRIME1(lime_font_load_file);
	DEFINE_PRIME4(lime_font_render_glyph);
	DEFINE_PRIME4(lime_font_render_glyphs);
	DEFINE_PRIME2v(lime_font_set_size);
	DEFINE_PRIME0v(lime_font_initialize_library);
	DEFINE_PRIME0v(lime_font_shutdown_library);
	DEFINE_PRIME1v(lime_gamepad_add_mappings);
	DEFINE_PRIME2v(lime_gamepad_event_manager_register);
	DEFINE_PRIME1(lime_gamepad_get_device_guid);
	DEFINE_PRIME1(lime_gamepad_get_device_name);
	DEFINE_PRIME1(lime_gamepad_get_device_type);
	DEFINE_PRIME2(lime_gamepad_get_button_label);
	DEFINE_PRIME1(lime_gamepad_get_power_info);
	DEFINE_PRIME1(lime_gamepad_has_rumble);
	DEFINE_PRIME4(lime_gamepad_rumble);
	DEFINE_PRIME1(lime_gamepad_has_rumble_triggers);
	DEFINE_PRIME4(lime_gamepad_rumble_triggers);
	DEFINE_PRIME1(lime_gamepad_has_rgb_led);
	DEFINE_PRIME1(lime_gamepad_has_mono_led);
	DEFINE_PRIME4(lime_gamepad_set_led);
	DEFINE_PRIME2(lime_gamepad_has_sensor);
	DEFINE_PRIME3(lime_gamepad_set_sensor_enabled);
	DEFINE_PRIME2(lime_gamepad_is_sensor_enabled);
	DEFINE_PRIME2(lime_gamepad_get_sensor_data_rate);
	DEFINE_PRIME2(lime_gamepad_get_sensor_data);
	DEFINE_PRIME2(lime_gzip_compress);
	DEFINE_PRIME2(lime_gzip_decompress);
	DEFINE_PRIME4(lime_image_encode);
	DEFINE_PRIME2(lime_image_load_bytes);
	DEFINE_PRIME2(lime_image_load_file);
	DEFINE_PRIME0(lime_jni_getenv);
	DEFINE_PRIME2v(lime_joystick_event_manager_register);
	DEFINE_PRIME1(lime_joystick_get_device_guid);
	DEFINE_PRIME1(lime_joystick_get_device_name);
	DEFINE_PRIME1(lime_joystick_get_device_type);
	DEFINE_PRIME1(lime_joystick_get_power_info);
	DEFINE_PRIME1(lime_joystick_get_num_axes);
	DEFINE_PRIME1(lime_joystick_get_num_buttons);
	DEFINE_PRIME1(lime_joystick_get_num_hats);
	DEFINE_PRIME1(lime_joystick_has_rumble);
	DEFINE_PRIME4(lime_joystick_rumble);
	DEFINE_PRIME1(lime_joystick_has_rumble_triggers);
	DEFINE_PRIME4(lime_joystick_rumble_triggers);
	DEFINE_PRIME1(lime_joystick_has_rgb_led);
	DEFINE_PRIME1(lime_joystick_has_mono_led);
	DEFINE_PRIME4(lime_joystick_set_led);
	DEFINE_PRIME2(lime_joystick_has_sensor);
	DEFINE_PRIME3(lime_joystick_set_sensor_enabled);
	DEFINE_PRIME2(lime_joystick_is_sensor_enabled);
	DEFINE_PRIME2(lime_joystick_get_sensor_data_rate);
	DEFINE_PRIME2(lime_joystick_get_sensor_data);
	DEFINE_PRIME1(lime_key_code_from_scan_code);
	DEFINE_PRIME1(lime_key_code_to_scan_code);
	DEFINE_PRIME2v(lime_key_event_manager_register);
	DEFINE_PRIME2(lime_lzma_compress);
	DEFINE_PRIME2(lime_lzma_decompress);
	DEFINE_PRIME2v(lime_mouse_event_manager_register);
	DEFINE_PRIME2v(lime_orientation_event_manager_register);
	DEFINE_PRIME2(lime_png_decode_bytes);
	DEFINE_PRIME2(lime_png_decode_file);
	DEFINE_PRIME2(lime_jpeg_decode_bytes);
	DEFINE_PRIME2(lime_jpeg_decode_file);
	DEFINE_PRIME2(lime_bmp_decode_bytes);
	DEFINE_PRIME2(lime_bmp_decode_file);
	DEFINE_PRIME2(lime_svg_decode_bytes);
	DEFINE_PRIME2(lime_svg_decode_file);
	DEFINE_PRIME4(lime_svg_decode_sized_bytes);
	DEFINE_PRIME4(lime_svg_decode_sized_file);
	DEFINE_PRIME2(lime_gif_decode_bytes);
	DEFINE_PRIME2(lime_gif_decode_file);
	DEFINE_PRIME2(lime_webp_decode_bytes);
	DEFINE_PRIME2(lime_webp_decode_file);
	DEFINE_PRIME2v(lime_render_event_manager_register);
	DEFINE_PRIME0(lime_system_get_allow_screen_timeout);
	DEFINE_PRIME0(lime_system_get_device_model);
	DEFINE_PRIME0(lime_system_get_device_vendor);
	DEFINE_PRIME3(lime_system_get_directory);
	DEFINE_PRIME1(lime_system_get_display);
	DEFINE_PRIME0(lime_system_get_num_displays);
	DEFINE_PRIME0(lime_system_get_platform_label);
	DEFINE_PRIME0(lime_system_get_platform_name);
	DEFINE_PRIME0(lime_system_get_platform_version);
	DEFINE_PRIME0(lime_system_get_timer);
	DEFINE_PRIME0(lime_system_get_theme);
	DEFINE_PRIME0(lime_system_get_power_info);
	DEFINE_PRIME1(lime_system_get_windows_console_mode);
	DEFINE_PRIME1v(lime_system_open_file);
	DEFINE_PRIME2v(lime_system_open_url);
	DEFINE_PRIME1(lime_system_set_allow_screen_timeout);
	DEFINE_PRIME1(lime_system_get_hint);
	DEFINE_PRIME2v(lime_system_set_hint);
	DEFINE_PRIME2(lime_system_set_windows_console_mode);
	DEFINE_PRIME0(lime_system_get_preferred_locales);
	DEFINE_PRIME2v(lime_sensor_event_manager_register);
	DEFINE_PRIME0(lime_sensor_get_devices);
	DEFINE_PRIME1(lime_sensor_open);
	DEFINE_PRIME1(lime_sensor_close);
	DEFINE_PRIME1(lime_sensor_get_device_name);
	DEFINE_PRIME1(lime_sensor_get_device_type);
	DEFINE_PRIME2v(lime_text_event_manager_register);
	DEFINE_PRIME2v(lime_touch_event_manager_register);
	DEFINE_PRIME5(lime_window_alert);
	DEFINE_PRIME2v(lime_gesture_event_manager_register);
	DEFINE_PRIME2(lime_window_set_vsync_mode);
	DEFINE_PRIME1v(lime_window_close);
	DEFINE_PRIME1v(lime_window_context_flip);
	DEFINE_PRIME1v(lime_window_context_make_current);
	DEFINE_PRIME5(lime_window_create);
	DEFINE_PRIME2v(lime_window_event_manager_register);
	DEFINE_PRIME1v(lime_window_focus);
	DEFINE_PRIME1(lime_window_get_handle);
	DEFINE_PRIME1(lime_window_get_context);
	DEFINE_PRIME1(lime_window_get_display);
	DEFINE_PRIME1(lime_window_get_display_mode);
	DEFINE_PRIME1(lime_window_get_height);
	DEFINE_PRIME1(lime_window_get_id);
	DEFINE_PRIME1(lime_window_get_mouse_lock);
	DEFINE_PRIME1(lime_window_get_scale);
	DEFINE_PRIME1(lime_window_get_display_scale);
	DEFINE_PRIME1(lime_window_get_text_input_enabled);
	DEFINE_PRIME1(lime_window_get_width);
	DEFINE_PRIME1(lime_window_get_x);
	DEFINE_PRIME1(lime_window_get_y);
	DEFINE_PRIME3v(lime_window_move);
	DEFINE_PRIME3v(lime_window_read_pixels);
	DEFINE_PRIME3v(lime_window_resize);
	DEFINE_PRIME3v(lime_window_set_minimum_size);
	DEFINE_PRIME3v(lime_window_set_maximum_size);
	DEFINE_PRIME2(lime_window_set_borderless);
	DEFINE_PRIME2v(lime_window_set_cursor);
	DEFINE_PRIME2v(lime_window_set_display_mode);
	DEFINE_PRIME2(lime_window_set_fullscreen);
	DEFINE_PRIME2v(lime_window_set_icon);
	DEFINE_PRIME2(lime_window_set_maximized);
	DEFINE_PRIME2(lime_window_set_minimized);
	DEFINE_PRIME2v(lime_window_set_mouse_lock);
	DEFINE_PRIME2(lime_window_set_resizable);
	DEFINE_PRIME2v(lime_window_set_text_input_enabled);
	DEFINE_PRIME2v(lime_window_set_text_input_rect);
	DEFINE_PRIME2(lime_window_set_title);
	DEFINE_PRIME2(lime_window_set_visible);
	DEFINE_PRIME2(lime_window_set_always_on_top);
	DEFINE_PRIME3v(lime_window_warp_mouse);
	DEFINE_PRIME1(lime_window_get_opacity);
	DEFINE_PRIME2v(lime_window_set_opacity);
	DEFINE_PRIME2(lime_animation_decoder_open_file);
	DEFINE_PRIME2(lime_animation_decoder_open_bytes);
	DEFINE_PRIME2(lime_animation_decoder_get_frame);
	DEFINE_PRIME1(lime_animation_decoder_get_status);
	DEFINE_PRIME1(lime_animation_decoder_reset);
	DEFINE_PRIME2(lime_zlib_compress);
	DEFINE_PRIME2(lime_zlib_decompress);
	DEFINE_PRIME0(lime_touch_get_devices);
	DEFINE_PRIME1(lime_touch_get_device_name);
	DEFINE_PRIME1(lime_touch_get_device_type);

} // namespace lime

#ifdef LIME_CAIRO
extern "C" int lime_cairo_register_prims();
#else
extern "C" int lime_cairo_register_prims()
{
	return 0;
}
#endif

#ifdef LIME_HARFBUZZ
extern "C" int lime_harfbuzz_register_prims();
#else
extern "C" int lime_harfbuzz_register_prims()
{
	return 0;
}
#endif

#ifdef LIME_MINIAUDIO
extern "C" int lime_ma_register_prims();
#else
extern "C" int lime_ma_register_prims()
{
	return 0;
}
#endif

#ifdef LIME_OPENGL
extern "C" int lime_opengl_register_prims();
#else
extern "C" int lime_opengl_register_prims()
{
	return 0;
}
#endif

#ifdef LIME_BGFX
extern "C" int lime_bgfx_register_prims();
#else
extern "C" int lime_bgfx_register_prims()
{
	return 0;
}
#endif

extern "C" int lime_register_prims()
{
	lime_cairo_register_prims();
	lime_harfbuzz_register_prims();
	lime_ma_register_prims();
	lime_opengl_register_prims();
	lime_bgfx_register_prims();

	return 0;
}

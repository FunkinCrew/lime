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

namespace lime
{

	// Application Functions

	void gc_application(value handle)
	{
		delete (Application *)val_data(handle);
	}

	value lime_application_create()
	{
		return CFFIPointer(new Application(), gc_application);
	}

	void lime_application_init(value application)
	{
		((Application *)val_data(application))->Init();
	}

	int lime_application_exec(value application)
	{
		return ((Application *)val_data(application))->Exec();
	}

	bool lime_application_update(value application)
	{
		return ((Application *)val_data(application))->Update();
	}

	int lime_application_quit(value application)
	{
		return ((Application *)val_data(application))->Quit();
	}

	int lime_application_alert(value application, int type, value message, value title, value buttons)
	{
		return ((Application *)val_data(application))->Alert(type, message, title, buttons);
	}

	void lime_application_set_frame_rate(value application, double frameRate)
	{
		((Application *)val_data(application))->SetFrameRate(frameRate);
	}

	// Event manager functions for the Application

	void lime_application_event_manager_register(value callback, value eventObject)
	{
		ApplicationEvent::callback = new AutoGCRoot(callback);
		ApplicationEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_clipboard_event_manager_register(value callback, value eventObject)
	{
		ClipboardEvent::callback = new AutoGCRoot(callback);
		ClipboardEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_drop_event_manager_register(value callback, value eventObject)
	{
		DropEvent::callback = new AutoGCRoot(callback);
		DropEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_gamepad_event_manager_register(value callback, value eventObject)
	{
		GamepadEvent::callback = new AutoGCRoot(callback);
		GamepadEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_joystick_event_manager_register(value callback, value eventObject)
	{
		JoystickEvent::callback = new AutoGCRoot(callback);
		JoystickEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_key_event_manager_register(value callback, value eventObject)
	{
		KeyEvent::callback = new AutoGCRoot(callback);
		KeyEvent::eventObject = new AutoGCRoot(eventObject);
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

	void lime_render_event_manager_register(value callback, value eventObject)
	{
		RenderEvent::callback = new AutoGCRoot(callback);
		RenderEvent::eventObject = new AutoGCRoot(eventObject);
	}

	void lime_sensor_event_manager_register(value callback, value eventObject)
	{
		SensorEvent::callback = new AutoGCRoot(callback);
		SensorEvent::eventObject = new AutoGCRoot(eventObject);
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

	void lime_window_event_manager_register(value callback, value eventObject)
	{
		WindowEvent::callback = new AutoGCRoot(callback);
		WindowEvent::eventObject = new AutoGCRoot(eventObject);
	}

	// Image decoding functions for specfic formats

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

	bool lime_bmp_decode_file(value path, value buffer)
	{
		File file(val_string(path), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = BMP::Decode(&file, &imageBuffer);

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

	bool lime_gif_decode_file(value path, value buffer)
	{
		File file(val_string(path), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = GIF::Decode(&file, &imageBuffer);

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

	bool lime_jpeg_decode_file(value path, value buffer)
	{
		File file(val_string(path), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = JPEG::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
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

	bool lime_png_decode_file(value path, value buffer)
	{
		File file(val_string(path), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = PNG::Decode(&file, &imageBuffer);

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

	bool lime_svg_decode_file(value path, value buffer)
	{
		File file(val_string(path), "rb");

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

	bool lime_svg_decode_sized_file(value path, int width, int height, value buffer)
	{
		File file(val_string(path), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = SVG::DecodeSized(&file, width, height, &imageBuffer);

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

	bool lime_webp_decode_file(value path, value buffer)
	{
		File file(val_string(path), "rb");

		if (file.handle)
		{
			ImageBuffer imageBuffer(buffer);

			bool success = WEBP::Decode(&file, &imageBuffer);

			file.Close();

			return success;
		}

		return false;
	}

	// Animation decoder functions

	void gc_animation_decoder(value handle)
	{
		delete (AnimationDecoder *)val_data(handle);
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

	bool lime_animation_decoder_get_frame(value animation_decoder, value frame)
	{
		return ((AnimationDecoder *)val_data(animation_decoder))->GetFrame(frame);
	}

	int lime_animation_decoder_get_status(value animation_decoder)
	{
		return ((AnimationDecoder *)val_data(animation_decoder))->GetStatus();
	}

	bool lime_animation_decoder_reset(value animation_decoder)
	{
		return ((AnimationDecoder *)val_data(animation_decoder))->Reset();
	}

	// Image decoding/encoding functions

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

	// Clipboard functions

	value lime_clipboard_get_mime_types()
	{
		return Clipboard::GetMimeTypes();
	}

	value lime_clipboard_get_text()
	{
		return Clipboard::GetText();
	}

	bool lime_clipboard_has_text()
	{
		return Clipboard::HasText();
	}

	bool lime_clipboard_set_text(value text)
	{
		return Clipboard::SetText(text);
	}

	bool lime_clipboard_get_data(value mime_type, value bytes)
	{
		return Clipboard::GetData(mime_type, bytes);
	}

	bool lime_clipboard_has_data(value mime_type)
	{
		return Clipboard::HasData(mime_type);
	}

	bool lime_clipboard_set_data(value mime_types, value callback)
	{
		return Clipboard::SetData(mime_types, callback);
	}

	// Sensor functions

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
		return Sensor::GetDeviceName(id);
	}

	int lime_sensor_get_device_type(int id)
	{
		return Sensor::GetDeviceType(id);
	}

	// System functions

	value lime_system_get_device_model()
	{
		return System::GetDeviceModel();
	}

	value lime_system_get_device_vendor()
	{
		return System::GetDeviceVendor();
	}

	int lime_system_get_device_form_factor()
	{
		return System::GetDeviceFormFactor();
	}

	bool lime_system_is_chromebook()
	{
		return System::IsChromebook();
	}

	bool lime_system_is_dex_mode()
	{
		return System::IsDeXMode();
	}

	bool lime_system_is_google_play_on_pc()
	{
		return System::IsGooglePlayOnPC();
	}

	bool lime_system_is_ubuntu_touch()
	{
		return System::IsUbuntuTouch();
	}

	value lime_system_get_platform_label()
	{
		return System::GetPlatformLabel();
	}

	value lime_system_get_platform_name()
	{
		return System::GetPlatformName();
	}

	value lime_system_get_platform_version()
	{
		return System::GetPlatformVersion();
	}

	int lime_system_get_sdk_version()
	{
		return System::GetSDKVersion();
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

	bool lime_system_get_allow_screen_timeout()
	{
		return System::GetAllowScreenTimeout();
	}

	bool lime_system_set_allow_screen_timeout(bool allow)
	{
		return System::SetAllowScreenTimeout(allow);
	}

	bool lime_system_show_toast(value message, int duration, int gravity, int xoffset, int yoffset)
	{
		return System::ShowToast(val_string(message), duration, gravity, xoffset, yoffset);
	}

	bool lime_system_request_permission(value permission, value callback)
	{
		return System::RequestPermission(val_string(permission), callback);
	}

	void lime_system_open_file(value path)
	{
		System::OpenFile(val_string(path));
	}

	void lime_system_open_url(value url, value target)
	{
		System::OpenURL(val_string(url), val_string(target));
	}

	value lime_system_get_hint(value key)
	{
		return System::GetHint(val_string(key));
	}

	void lime_system_set_hint(value key, value hintValue)
	{
		System::SetHint(val_string(key), val_string(hintValue));
	}

	value lime_system_get_preferred_locales()
	{
		return System::GetPreferredLocales();
	}

	value lime_system_get_directory(int type, value company, value title)
	{
		return System::GetDirectory((SystemDirectory)type, val_string(company), val_string(title));
	}

	int lime_system_get_num_displays()
	{
		return System::GetNumDisplays();
	}

	bool lime_system_get_display(int id, value display)
	{
		return System::GetDisplay(id, display);
	}

	value lime_system_get_supported_display_modes(int id)
	{
		return System::GetSupportedDisplayModes(id);
	}

	int lime_system_get_windows_console_mode(int handleType)
	{
#if defined(HX_WINDOWS)
		return System::GetWindowsConsoleMode(handleType);
#else
		return 0;
#endif
	}

	bool lime_system_set_windows_console_mode(int handleType, int mode)
	{
#if defined(HX_WINDOWS)
		return System::SetWindowsConsoleMode(handleType, mode);
#else
		return false;
#endif
	}

	// Font functions

	void lime_font_initialize_library()
	{
		Font::InitializeLibrary();
	}

	void lime_font_shutdown_library()
	{
		Font::ShutdownLibrary();
	}

	void gc_font(value handle)
	{
		delete (Font *)val_data(handle);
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

	int lime_font_get_ascender(value font)
	{
		return ((Font *)val_data(font))->GetAscender();
	}

	int lime_font_get_descender(value font)
	{
		return ((Font *)val_data(font))->GetDescender();
	}

	value lime_font_get_family_name(value font)
	{
		return ((Font *)val_data(font))->GetFamilyName();
	}

	int lime_font_get_glyph_index(value font, value character)
	{
		return ((Font *)val_data(font))->GetGlyphIndex(val_string(character));
	}

	value lime_font_get_glyph_indices(value font, value characters)
	{
		return ((Font *)val_data(font))->GetGlyphIndices(val_string(characters));
	}

	value lime_font_get_glyph_metrics(value font, int index)
	{
		return ((Font *)val_data(font))->GetGlyphMetrics(index);
	}

	value lime_font_get_glyph_kerning(value font, int leftIndex, int rightIndex)
	{
		return ((Font *)val_data(font))->GetKerning(leftIndex, rightIndex);
	}

	int lime_font_get_height(value font)
	{
		return ((Font *)val_data(font))->GetHeight();
	}

	int lime_font_get_num_glyphs(value font)
	{
		return ((Font *)val_data(font))->GetNumGlyphs();
	}

	int lime_font_get_underline_position(value font)
	{
		return ((Font *)val_data(font))->GetUnderlinePosition();
	}

	int lime_font_get_underline_thickness(value font)
	{
		return ((Font *)val_data(font))->GetUnderlineThickness();
	}

	int lime_font_get_strikethrough_position(value font)
	{
		return ((Font *)val_data(font))->GetStrikethroughPosition();
	}

	int lime_font_get_strikethrough_thickness(value font)
	{
		return ((Font *)val_data(font))->GetStrikethroughThickness();
	}

	int lime_font_get_units_per_em(value font)
	{
		return ((Font *)val_data(font))->GetUnitsPerEM();
	}

	int lime_font_render_glyph(value font, int index, value data, int flags)
	{
		return ((Font *)val_data(font))->RenderGlyph(index, data, 0, flags);
	}

	int lime_font_render_glyphs(value font, value indices, value data, int flags)
	{
		return ((Font *)val_data(font))->RenderGlyphs(indices, data, flags);
	}

	void lime_font_set_size(value font, int size)
	{
		((Font *)val_data(font))->SetSize(size);
	}

	// File dialog functions

	void lime_file_dialog_open_directory(value window, value title, value callback, value defaultPath, bool allowMultiple)
	{
		FileDialog::OpenDirectory(val_is_null(window) ? nullptr : (Window *)val_data(window), title, callback, defaultPath, allowMultiple);
	}

	void lime_file_dialog_open_file(value window, value title, value callback, value names, value patterns, int filterCount, value defaultPath, bool allowMultiple)
	{
		FileDialog::OpenFile(val_is_null(window) ? nullptr : (Window *)val_data(window), title, callback, names, patterns, filterCount, defaultPath, allowMultiple);
	}

	void lime_file_dialog_save_file(value window, value title, value callback, value names, value patterns, int filterCount, value defaultPath)
	{
		FileDialog::SaveFile(val_is_null(window) ? nullptr : (Window *)val_data(window), title, callback, names, patterns, filterCount, defaultPath);
	}

	// Gamepad functions

	value lime_gamepad_get_device_guid(int id)
	{
		return Gamepad::GetDeviceGUID(id);
	}

	value lime_gamepad_get_device_name(int id)
	{
		return Gamepad::GetDeviceName(id);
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

	// Joystick functions

	value lime_joystick_get_device_guid(int id)
	{
		return Joystick::GetDeviceGUID(id);
	}

	value lime_joystick_get_device_name(int id)
	{
		return Joystick::GetDeviceName(id);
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

	// Keycode functions

	int lime_key_code_from_scan_code(int scanCode)
	{
		return KeyCode::FromScanCode(scanCode);
	}

	int lime_key_code_to_scan_code(int keyCode)
	{
		return KeyCode::ToScanCode(keyCode);
	}

	// Touch functions

	value lime_touch_get_devices()
	{
		return Touch::GetDevices();
	}

	value lime_touch_get_device_name(int id)
	{
		return Touch::GetDeviceName(id);
	}

	int lime_touch_get_device_type(int id)
	{
		return Touch::GetDeviceType(id);
	}

	// Window functions

	void gc_window(value handle)
	{
		delete (Window *)val_data(handle);
	}

	value lime_window_create(value application, int width, int height, int flags, value title)
	{
		return CFFIPointer(new Window((Application *)val_data(application), width, height, flags, val_string(title)), gc_window);
	}

	bool lime_window_set_always_on_top(value window, bool alwaysOnTop)
	{
		((Window *)val_data(window))->SetAlwaysOnTop(alwaysOnTop);

		return alwaysOnTop;
	}

	bool lime_window_set_borderless(value window, bool borderless)
	{
		((Window *)val_data(window))->SetBorderless(borderless);

		return borderless;
	}

	double lime_window_get_context(value window)
	{
		return (uintptr_t)((Window *)val_data(window))->GetContext();
	}

	void lime_window_set_cursor(value window, int cursor)
	{
		((Window *)val_data(window))->SetCursor((SystemCursor)cursor);
	}

	int lime_window_get_display(value window)
	{
		return ((Window *)val_data(window))->GetDisplay();
	}

	value lime_window_get_display_mode(value window)
	{
		return ((Window *)val_data(window))->GetDisplayMode();
	}

	void lime_window_set_display_mode(value window, value displayMode)
	{
		((Window *)val_data(window))->SetDisplayMode(displayMode);
	}

	double lime_window_get_display_scale(value window)
	{
		return ((Window *)val_data(window))->GetDisplayScale();
	}

	bool lime_window_set_fullscreen(value window, bool fullscreen)
	{
		((Window *)val_data(window))->SetFullscreen(fullscreen);

		return fullscreen;
	}

	double lime_window_get_handle(value window)
	{
		return (uintptr_t)((Window *)val_data(window))->GetHandle();
	}

	int lime_window_get_height(value window)
	{
		return ((Window *)val_data(window))->GetHeight();
	}

	int lime_window_get_width(value window)
	{
		return ((Window *)val_data(window))->GetWidth();
	}

	void lime_window_resize(value window, int width, int height)
	{
		((Window *)val_data(window))->Resize(width, height);
	}

	void lime_window_set_minimum_size(value window, int width, int height)
	{
		((Window *)val_data(window))->SetMinimumSize(width, height);
	}

	void lime_window_set_maximum_size(value window, int width, int height)
	{
		((Window *)val_data(window))->SetMaximumSize(width, height);
	}

	void lime_window_set_icon(value window, value buffer)
	{
		((Window *)val_data(window))->SetIcon(buffer);
	}

	void lime_window_set_icon_with_alternatives(value window, value buffer, value altBuffers)
	{
		((Window *)val_data(window))->SetIconWithAlternatives(buffer, altBuffers);
	}

	int32_t lime_window_get_id(value window)
	{
		return (int32_t)((Window *)val_data(window))->GetID();
	}

	bool lime_window_set_maximized(value window, bool maximized)
	{
		((Window *)val_data(window))->SetMaximized(maximized);

		return maximized;
	}

	bool lime_window_set_minimized(value window, bool minimized)
	{
		((Window *)val_data(window))->SetMinimized(minimized);

		return minimized;
	}

	bool lime_window_get_mouse_lock(value window)
	{
		return ((Window *)val_data(window))->GetMouseLock();
	}

	void lime_window_set_mouse_lock(value window, bool mouseLock)
	{
		((Window *)val_data(window))->SetMouseLock(mouseLock);
	}

	double lime_window_get_opacity(value window)
	{
		return ((Window *)val_data(window))->GetOpacity();
	}

	void lime_window_set_opacity(value window, double opacity)
	{
		((Window *)val_data(window))->SetOpacity(opacity);
	}

	bool lime_window_set_resizable(value window, bool resizable)
	{
		return ((Window *)val_data(window))->SetResizable(resizable);
	}

	double lime_window_get_scale(value window)
	{
		return ((Window *)val_data(window))->GetScale();
	}

	bool lime_window_get_text_input_enabled(value window)
	{
		return ((Window *)val_data(window))->GetTextInputEnabled();
	}

	void lime_window_set_text_input_enabled(value window, bool enabled)
	{
		((Window *)val_data(window))->SetTextInputEnabled(enabled);
	}

	void lime_window_set_text_input_rect(value window, value rect)
	{
		((Window *)val_data(window))->SetTextInputRect(rect);
	}

	value lime_window_set_title(value window, value title)
	{
		((Window *)val_data(window))->SetTitle(val_string(title));

		return title;
	}

	bool lime_window_set_visible(value window, bool visible)
	{
		return ((Window *)val_data(window))->SetVisible(visible);
	}

	bool lime_window_set_vsync_mode(value window, int mode)
	{
		return ((Window *)val_data(window))->SetVSyncMode(mode);
	}

	int lime_window_get_x(value window)
	{
		return ((Window *)val_data(window))->GetX();
	}

	int lime_window_get_y(value window)
	{
		return ((Window *)val_data(window))->GetY();
	}

	void lime_window_move(value window, int x, int y)
	{
		((Window *)val_data(window))->Move(x, y);
	}

	int lime_window_alert(value window, int type, value message, value title, value buttons)
	{
		return ((Window *)val_data(window))->Alert(type, message, title, buttons);
	}

	void lime_window_close(value window)
	{
		((Window *)val_data(window))->Close();
	}

	void lime_window_context_flip(value window)
	{
		((Window *)val_data(window))->ContextFlip();
	}

	void lime_window_context_make_current(value window)
	{
		((Window *)val_data(window))->ContextMakeCurrent();
	}

	void lime_window_focus(value window)
	{
		((Window *)val_data(window))->Focus();
	}

	void lime_window_warp_mouse(value window, int x, int y)
	{
		((Window *)val_data(window))->WarpMouse(x, y);
	}

	// Compression/Decompression functions

	bool lime_lzma_compress(value buffer, value bytes)
	{
		return LZMA::Compress(buffer, bytes);
	}

	bool lime_lzma_decompress(value buffer, value bytes)
	{
		return LZMA::Decompress(buffer, bytes);
	}

	bool lime_deflate_compress(value buffer, value bytes)
	{
		return Zlib::Compress(DEFLATE, buffer, bytes);
	}

	bool lime_deflate_decompress(value buffer, value bytes)
	{
		return Zlib::Decompress(DEFLATE, buffer, bytes);
	}

	bool lime_gzip_compress(value buffer, value bytes)
	{
		return Zlib::Compress(GZIP, buffer, bytes);
	}

	bool lime_gzip_decompress(value buffer, value bytes)
	{
		return Zlib::Decompress(GZIP, buffer, bytes);
	}

	bool lime_zlib_compress(value buffer, value bytes)
	{
		return Zlib::Compress(ZLIB, buffer, bytes);
	}

	bool lime_zlib_decompress(value buffer, value bytes)
	{
		return Zlib::Decompress(ZLIB, buffer, bytes);
	}

	// Bytes functions

	int lime_bytes_read_file(value path, value bytes)
	{
		File file(val_string(path), "rb");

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

	void lime_bytes_write_file(value path, value bytes)
	{
		File file(val_string(path), "wb");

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

	double lime_bytes_get_data_pointer(value bytes)
	{
		if (val_is_null(bytes))
		{
			return 0;
		}

		Bytes data(bytes);

		return (uintptr_t)data.b;
	}

	double lime_bytes_get_data_pointer_offset(value bytes, int offset)
	{
		if (val_is_null(bytes))
		{
			return 0;
		}

		Bytes data(bytes);

		return (uintptr_t)data.b + offset;
	}

	// Haxe Resource Initialization (This is used in order to retrive embeded resources by `haxe` in `CFFI`, as of rn, only BGFX's ShaderC uses it)

	void lime_haxe_resource_init(value listNames, value getBytes)
	{
		HaxeResource::Init(val_is_null(listNames) ? NULL : new AutoGCRoot(listNames), val_is_null(getBytes) ? NULL : new AutoGCRoot(getBytes));
	}

	// Neko helper functions

	double lime_cffi_get_native_pointer(value handle)
	{
		return (uintptr_t)val_data(handle);
	}

	double lime_data_pointer_offset(double pointer, int offset)
	{
		return (uintptr_t)pointer + offset;
	}

	// Define Prims macros so `hxcpp` can properly load these fuckers via the `Prime.load` shit

	DEFINE_PRIME0(lime_application_create);
	DEFINE_PRIME1v(lime_application_init);
	DEFINE_PRIME1(lime_application_exec);
	DEFINE_PRIME1(lime_application_update);
	DEFINE_PRIME1(lime_application_quit);
	DEFINE_PRIME5(lime_application_alert);
	DEFINE_PRIME2v(lime_application_set_frame_rate);
	DEFINE_PRIME2v(lime_application_event_manager_register);
	DEFINE_PRIME2v(lime_clipboard_event_manager_register);
	DEFINE_PRIME2v(lime_drop_event_manager_register);
	DEFINE_PRIME2v(lime_gamepad_event_manager_register);
	DEFINE_PRIME2v(lime_joystick_event_manager_register);
	DEFINE_PRIME2v(lime_key_event_manager_register);
	DEFINE_PRIME2v(lime_mouse_event_manager_register);
	DEFINE_PRIME2v(lime_orientation_event_manager_register);
	DEFINE_PRIME2v(lime_render_event_manager_register);
	DEFINE_PRIME2v(lime_sensor_event_manager_register);
	DEFINE_PRIME2v(lime_text_event_manager_register);
	DEFINE_PRIME2v(lime_touch_event_manager_register);
	DEFINE_PRIME2v(lime_gesture_event_manager_register);
	DEFINE_PRIME2v(lime_window_event_manager_register);
	DEFINE_PRIME2(lime_bmp_decode_bytes);
	DEFINE_PRIME2(lime_bmp_decode_file);
	DEFINE_PRIME2(lime_gif_decode_bytes);
	DEFINE_PRIME2(lime_gif_decode_file);
	DEFINE_PRIME2(lime_jpeg_decode_bytes);
	DEFINE_PRIME2(lime_jpeg_decode_file);
	DEFINE_PRIME2(lime_png_decode_bytes);
	DEFINE_PRIME2(lime_png_decode_file);
	DEFINE_PRIME2(lime_svg_decode_bytes);
	DEFINE_PRIME2(lime_svg_decode_file);
	DEFINE_PRIME4(lime_svg_decode_sized_bytes);
	DEFINE_PRIME4(lime_svg_decode_sized_file);
	DEFINE_PRIME2(lime_webp_decode_bytes);
	DEFINE_PRIME2(lime_webp_decode_file);
	DEFINE_PRIME2(lime_animation_decoder_open_bytes);
	DEFINE_PRIME2(lime_animation_decoder_open_file);
	DEFINE_PRIME2(lime_animation_decoder_get_frame);
	DEFINE_PRIME1(lime_animation_decoder_get_status);
	DEFINE_PRIME1(lime_animation_decoder_reset);
	DEFINE_PRIME4(lime_image_encode);
	DEFINE_PRIME2(lime_image_load_bytes);
	DEFINE_PRIME2(lime_image_load_file);
	DEFINE_PRIME0(lime_clipboard_get_mime_types);
	DEFINE_PRIME0(lime_clipboard_get_text);
	DEFINE_PRIME0(lime_clipboard_has_text);
	DEFINE_PRIME1v(lime_clipboard_set_text);
	DEFINE_PRIME2(lime_clipboard_get_data);
	DEFINE_PRIME1(lime_clipboard_has_data);
	DEFINE_PRIME2(lime_clipboard_set_data);
	DEFINE_PRIME0(lime_sensor_get_devices);
	DEFINE_PRIME1(lime_sensor_open);
	DEFINE_PRIME1(lime_sensor_close);
	DEFINE_PRIME1(lime_sensor_get_device_name);
	DEFINE_PRIME1(lime_sensor_get_device_type);
	DEFINE_PRIME0(lime_system_get_device_model);
	DEFINE_PRIME0(lime_system_get_device_vendor);
	DEFINE_PRIME0(lime_system_get_device_form_factor);
	DEFINE_PRIME0(lime_system_is_chromebook);
	DEFINE_PRIME0(lime_system_is_dex_mode);
	DEFINE_PRIME0(lime_system_is_google_play_on_pc);
	DEFINE_PRIME0(lime_system_is_ubuntu_touch);
	DEFINE_PRIME0(lime_system_get_platform_label);
	DEFINE_PRIME0(lime_system_get_platform_name);
	DEFINE_PRIME0(lime_system_get_platform_version);
	DEFINE_PRIME0(lime_system_get_sdk_version);
	DEFINE_PRIME0(lime_system_get_timer);
	DEFINE_PRIME0(lime_system_get_theme);
	DEFINE_PRIME0(lime_system_get_power_info);
	DEFINE_PRIME0(lime_system_get_allow_screen_timeout);
	DEFINE_PRIME1(lime_system_set_allow_screen_timeout);
	DEFINE_PRIME5(lime_system_show_toast);
	DEFINE_PRIME2(lime_system_request_permission);
	DEFINE_PRIME1v(lime_system_open_file);
	DEFINE_PRIME2v(lime_system_open_url);
	DEFINE_PRIME1(lime_system_get_hint);
	DEFINE_PRIME2v(lime_system_set_hint);
	DEFINE_PRIME0(lime_system_get_preferred_locales);
	DEFINE_PRIME3(lime_system_get_directory);
	DEFINE_PRIME0(lime_system_get_num_displays);
	DEFINE_PRIME2(lime_system_get_display);
	DEFINE_PRIME1(lime_system_get_supported_display_modes);
	DEFINE_PRIME1(lime_system_get_windows_console_mode);
	DEFINE_PRIME2(lime_system_set_windows_console_mode);
	DEFINE_PRIME0v(lime_font_initialize_library);
	DEFINE_PRIME0v(lime_font_shutdown_library);
	DEFINE_PRIME1(lime_font_load_bytes);
	DEFINE_PRIME1(lime_font_load_file);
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
	DEFINE_PRIME4(lime_font_render_glyph);
	DEFINE_PRIME4(lime_font_render_glyphs);
	DEFINE_PRIME2v(lime_font_set_size);
	DEFINE_PRIME5v(lime_file_dialog_open_directory);
	DEFINE_PRIME8v(lime_file_dialog_open_file);
	DEFINE_PRIME7v(lime_file_dialog_save_file);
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
	DEFINE_PRIME0(lime_touch_get_devices);
	DEFINE_PRIME1(lime_touch_get_device_name);
	DEFINE_PRIME1(lime_touch_get_device_type);
	DEFINE_PRIME5(lime_window_create);
	DEFINE_PRIME2(lime_window_set_always_on_top);
	DEFINE_PRIME2(lime_window_set_borderless);
	DEFINE_PRIME1(lime_window_get_context);
	DEFINE_PRIME2v(lime_window_set_cursor);
	DEFINE_PRIME1(lime_window_get_display);
	DEFINE_PRIME1(lime_window_get_display_mode);
	DEFINE_PRIME2v(lime_window_set_display_mode);
	DEFINE_PRIME1(lime_window_get_display_scale);
	DEFINE_PRIME2(lime_window_set_fullscreen);
	DEFINE_PRIME1(lime_window_get_handle);
	DEFINE_PRIME1(lime_window_get_height);
	DEFINE_PRIME1(lime_window_get_width);
	DEFINE_PRIME3v(lime_window_resize);
	DEFINE_PRIME3v(lime_window_set_minimum_size);
	DEFINE_PRIME3v(lime_window_set_maximum_size);
	DEFINE_PRIME2v(lime_window_set_icon);
	DEFINE_PRIME3v(lime_window_set_icon_with_alternatives);
	DEFINE_PRIME1(lime_window_get_id);
	DEFINE_PRIME2(lime_window_set_maximized);
	DEFINE_PRIME2(lime_window_set_minimized);
	DEFINE_PRIME1(lime_window_get_mouse_lock);
	DEFINE_PRIME2v(lime_window_set_mouse_lock);
	DEFINE_PRIME1(lime_window_get_opacity);
	DEFINE_PRIME2v(lime_window_set_opacity);
	DEFINE_PRIME2(lime_window_set_resizable);
	DEFINE_PRIME1(lime_window_get_scale);
	DEFINE_PRIME1(lime_window_get_text_input_enabled);
	DEFINE_PRIME2v(lime_window_set_text_input_enabled);
	DEFINE_PRIME2v(lime_window_set_text_input_rect);
	DEFINE_PRIME2(lime_window_set_title);
	DEFINE_PRIME2(lime_window_set_visible);
	DEFINE_PRIME2(lime_window_set_vsync_mode);
	DEFINE_PRIME1(lime_window_get_x);
	DEFINE_PRIME1(lime_window_get_y);
	DEFINE_PRIME3v(lime_window_move);
	DEFINE_PRIME5(lime_window_alert);
	DEFINE_PRIME1v(lime_window_close);
	DEFINE_PRIME1v(lime_window_context_flip);
	DEFINE_PRIME1v(lime_window_context_make_current);
	DEFINE_PRIME1v(lime_window_focus);
	DEFINE_PRIME3v(lime_window_warp_mouse);
	DEFINE_PRIME2(lime_deflate_compress);
	DEFINE_PRIME2(lime_deflate_decompress);
	DEFINE_PRIME2(lime_gzip_compress);
	DEFINE_PRIME2(lime_gzip_decompress);
	DEFINE_PRIME2(lime_lzma_compress);
	DEFINE_PRIME2(lime_lzma_decompress);
	DEFINE_PRIME2(lime_zlib_compress);
	DEFINE_PRIME2(lime_zlib_decompress);
	DEFINE_PRIME2(lime_bytes_read_file);
	DEFINE_PRIME2v(lime_bytes_write_file);
	DEFINE_PRIME1(lime_bytes_get_data_pointer);
	DEFINE_PRIME2(lime_bytes_get_data_pointer_offset);
	DEFINE_PRIME2v(lime_haxe_resource_init);
	DEFINE_PRIME1(lime_cffi_get_native_pointer);
	DEFINE_PRIME2(lime_data_pointer_offset);

} // namespace lime

#ifdef LIME_CAIRO
extern "C" int lime_cairo_register_prims();
#endif
#ifdef LIME_HARFBUZZ
extern "C" int lime_harfbuzz_register_prims();
#endif
#ifdef LIME_MINIAUDIO
extern "C" int lime_ma_register_prims();
#endif
#ifdef LIME_OPENGL
extern "C" int lime_opengl_register_prims();
#endif
#ifdef LIME_BGFX
extern "C" int lime_bgfx_register_prims();
#endif
#ifdef ANDROID
extern "C" int lime_jni_register_prims();
#endif

extern "C" int lime_register_prims()
{
#ifdef LIME_CAIRO
	lime_cairo_register_prims();
#endif
#ifdef LIME_HARFBUZZ
	lime_harfbuzz_register_prims();
#endif
#ifdef LIME_MINIAUDIO
	lime_ma_register_prims();
#endif
#ifdef LIME_OPENGL
	lime_opengl_register_prims();
#endif
#ifdef LIME_BGFX
	lime_bgfx_register_prims();
#endif
#ifdef ANDROID
	lime_jni_register_prims();
#endif

	return 0;
}

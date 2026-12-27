#include <SDL3/SDL.h>
#include <system/Clipboard.h>
#include <system/System.h>
#include <utils/Bytes.h>
#include <vector>

namespace lime
{

	static const void *SDLCALL clipboardDataCallback(void *userdata, const char *mime_type, size_t *size)
	{
		if (mime_type)
		{
			AutoGCRoot *root = (AutoGCRoot *)userdata;

			value result = val_call1(root->get(), alloc_string(mime_type));

			if (!val_is_null(result))
			{
				Bytes data(result);

				(*size) = data.length;

				return data.b;
			}
		}

		(*size) = 0;

		return NULL;
	}

	static void SDLCALL clipboardCleanupCallback(void *userdata)
	{
		AutoGCRoot *root = (AutoGCRoot *)userdata;

		if (root)
		{
			delete root;
		}
	}

	value Clipboard::GetMimeTypes()
	{
		size_t count = 0;

		char **types = SDL_GetClipboardMimeTypes(&count);

		if (types)
		{
			value values = alloc_array(count);

			for (int i = 0; i < count; i++)
			{
				val_array_set_i(values, i, alloc_string(types[i]));
			}

			SDL_free(types);

			return values;
		}

		return alloc_null();
	}

	value Clipboard::GetText()
	{
		char *text = SDL_GetClipboardText();

		if (text)
		{
			value result = alloc_string(text);

			SDL_free(text);

			return result;
		}

		return alloc_null();
	}

	bool Clipboard::HasText()
	{
		return SDL_HasClipboardText();
	}

	bool Clipboard::SetText(value text)
	{
		return SDL_SetClipboardText(val_string(text));
	}

	bool Clipboard::GetData(value mime_type, value bytes)
	{
		size_t clipboardDataSize = 0;

		void *clipboardData = SDL_GetClipboardData(val_string(mime_type), &clipboardDataSize);

		if (clipboardData)
		{
			Bytes data(bytes);

			data.Resize(clipboardDataSize);

			if (clipboardDataSize > 0)
			{
				memcpy(data.b, clipboardData, clipboardDataSize);
			}

			SDL_free(clipboardData);

			return true;
		}

		return false;
	}

	bool Clipboard::HasData(value mime_type)
	{
		return SDL_HasClipboardData(val_string(mime_type));
	}

	bool Clipboard::SetData(value mime_types, value callback)
	{
		std::vector<const char *> types;

		for (int i = 0; i < val_array_size(mime_types); i++)
		{
			types.push_back(val_string(val_array_i(mime_types, i)));
		}

		// Theres an weird crash that could happen if we pass AutoGCRoot as the userdata on MacOS,
		// because SDL reads the userdata as a string when `text/plain;charset=utf-8` is the only type.
		// https://github.com/libsdl-org/SDL/blob/1f7849bc686f1cb29a8e9c228c37a7f300927ede/src/video/cocoa/SDL_cocoaclipboard.m#L238
		if (types.size() == 1 && SDL_strncmp(types[0], "text/plain;charset=utf-8", 24) == 0)
		{
			return false;
		}

		return SDL_SetClipboardData(clipboardDataCallback, clipboardCleanupCallback, new AutoGCRoot(callback), types.data(), types.size());
	}

} // namespace lime
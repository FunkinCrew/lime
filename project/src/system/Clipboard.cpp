#include <SDL3/SDL.h>
#include <system/Clipboard.h>
#include <system/System.h>

namespace lime
{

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

	bool Clipboard::SetText(const char *text)
	{
		return SDL_SetClipboardText(text);
	}

} // namespace lime
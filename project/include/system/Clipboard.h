#pragma once

#include <system/CFFI.h>

namespace lime
{

	class Clipboard
	{
	  public:
		static value GetMimeTypes();
		static value GetText();
		static bool HasText();
		static bool SetText(value text);
		static bool GetData(value mime_type, value bytes);
		static bool HasData(value mime_type);
		static bool SetData(value mime_types, value callback);
	};

} // namespace lime
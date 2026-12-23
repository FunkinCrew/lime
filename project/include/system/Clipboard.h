#pragma once

#include <system/CFFI.h>

namespace lime
{

	class Clipboard
	{
	  public:
		static value GetText();
		static bool HasText();
		static bool SetText(const char *text);
	};

} // namespace lime
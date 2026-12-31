#pragma once

#include <system/CFFI.h>
#include <utils/Bytes.h>

namespace lime
{

	class LZMA
	{
	  public:
		static bool Compress(value buffer, value bytes);
		static bool Decompress(value buffer, value bytes);
	};

} // namespace lime
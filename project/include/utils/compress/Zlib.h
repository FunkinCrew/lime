#pragma once

#include <system/CFFI.h>
#include <utils/Bytes.h>

namespace lime
{

	enum ZlibType
	{
		DEFLATE,
		GZIP,
		ZLIB
	};

	class Zlib
	{
	  public:
		static bool Compress(ZlibType type, value buffer, value bytes);
		static bool Decompress(ZlibType type, value buffer, value bytes);
	};

} // namespace lime
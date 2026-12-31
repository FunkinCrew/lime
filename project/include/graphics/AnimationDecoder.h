#pragma once

#include <utils/File.h>

namespace lime
{

	class AnimationDecoder
	{
	  public:
		AnimationDecoder();
		~AnimationDecoder();

		bool Open(File *file, const char *type);
		bool GetFrame(value frame);
		int GetStatus();
		bool Reset();

	  private:
		File *file;
		void *handle;
	};

} // namespace lime

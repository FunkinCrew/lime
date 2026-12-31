#include <graphics/AnimationDecoder.h>
#include <graphics/AnimationDecoderFrame.h>
#include <graphics/ImageBuffer.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

namespace lime
{
	AnimationDecoder::AnimationDecoder()
	{
		file = nullptr;
		handle = nullptr;
	}

	AnimationDecoder::~AnimationDecoder()
	{
		if (handle)
		{
			IMG_CloseAnimationDecoder((IMG_AnimationDecoder *)handle);
			handle = nullptr;
		}

		if (file)
		{
			file->Close();

			delete file;
		}
	}

	bool AnimationDecoder::Open(File *file, value type)
	{
		if (!file || !file->handle)
		{
			return false;
		}

		IMG_AnimationDecoder *decoder = IMG_CreateAnimationDecoder_IO((SDL_IOStream *)file->handle, false, val_string(type));

		if (!decoder)
		{
			file->Close();

			delete file;

			return false;
		}

		this->file = file;

		this->handle = decoder;

		return true;
	}

	bool AnimationDecoder::GetFrame(value frame)
	{
		if (!handle || val_is_null(frame))
		{
			return false;
		}

		AnimationDecoderFrame decodedFrame(frame);

		SDL_Surface *surface = nullptr;

		Uint64 frameDuration = 0;

		bool success = IMG_GetAnimationDecoderFrame((IMG_AnimationDecoder *)handle, &surface, &frameDuration);

		if (!success || !surface)
		{
			return false;
		}

		decodedFrame.duration = (int)frameDuration;

		if (surface->format != SDL_PIXELFORMAT_RGBA32)
		{
			SDL_Surface *old_surface = surface;
			surface = SDL_ConvertSurface(old_surface, SDL_PIXELFORMAT_RGBA32);
			SDL_DestroySurface(old_surface);
		}

		if (!surface)
		{
			return false;
		}

		decodedFrame.buffer->Resize(surface->w, surface->h, 32);

		memcpy(decodedFrame.buffer->data->buffer->b, surface->pixels, surface->h * surface->pitch);

		SDL_DestroySurface(surface);

		return true;
	}

	int AnimationDecoder::GetStatus()
	{
		return handle ? IMG_GetAnimationDecoderStatus((IMG_AnimationDecoder *)handle) : IMG_DECODER_STATUS_INVALID;
	}

	bool AnimationDecoder::Reset()
	{
		if (!handle)
		{
			return false;
		}

		return IMG_ResetAnimationDecoder((IMG_AnimationDecoder *)handle);
	}
} // namespace lime

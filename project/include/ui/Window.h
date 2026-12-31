#pragma once

#include <app/Application.h>
#include <graphics/ImageBuffer.h>
#include <math/Rectangle.h>
#include <SDL3/SDL.h>
#include <stdint.h>
#include <system/CFFI.h>
#include <system/DisplayMode.h>
#include <ui/Cursor.h>

namespace lime
{

	enum WindowVSyncMode
	{
		WINDOW_VSYNC_ADAPTIVE = -1,
		WINDOW_VSYNC_OFF = 0,
		WINDOW_VSYNC_ON = 1,
	};

	enum WindowFlags
	{
		WINDOW_FLAG_FULLSCREEN = 0x00000001,
		WINDOW_FLAG_TRANSPARENT = 0x00000002,
		WINDOW_FLAG_BORDERLESS = 0x00000004,
		WINDOW_FLAG_RESIZABLE = 0x00000008,
		WINDOW_FLAG_VSYNC = 0x00000010,
		WINDOW_FLAG_ANTIALIASING_2X = 0x00000020,
		WINDOW_FLAG_ANTIALIASING_4X = 0x00000040,
		WINDOW_FLAG_ANTIALIASING_8X = 0x00000080,
		WINDOW_FLAG_ALLOW_SHADERS = 0x00000100,
		WINDOW_FLAG_REQUIRE_SHADERS = 0x00000200,
		WINDOW_FLAG_DEPTH_BUFFER = 0x00000400,
		WINDOW_FLAG_STENCIL_BUFFER = 0x00000800,
		WINDOW_FLAG_ALLOW_HIGHDPI = 0x00001000,
		WINDOW_FLAG_HIDDEN = 0x00002000,
		WINDOW_FLAG_MINIMIZED = 0x00004000,
		WINDOW_FLAG_MAXIMIZED = 0x00008000,
		WINDOW_FLAG_ALWAYS_ON_TOP = 0x00010000,
		WINDOW_FLAG_COLOR_DEPTH_32_BIT = 0x00020000
	};

	class Application;

	struct Window
	{
		Application *currentApplication;
		int flags;
		SDL_Window *sdlWindow;
#ifdef LIME_OPENGL
		SDL_GLContext context;
#endif

		Window(Application *application, int width, int height, int flags, const char *title);
		~Window();

		bool CreateRenderer();
		void SetAlwaysOnTop(bool alwaysOnTop);
		void SetBorderless(bool borderless);
		void *GetContext();
		void SetCursor(SystemCursor cursor);
		int GetDisplay();
		value GetDisplayMode();
		void SetDisplayMode(value displayMode);
		double GetDisplayScale();
		void SetFullscreen(bool fullscreen);
		void *GetHandle();
		int GetHeight();
		int GetWidth();
		void Resize(int width, int height);
		void SetMinimumSize(int width, int height);
		void SetMaximumSize(int width, int height);
		void SetIcon(value buffer);
		void SetIconWithAlternatives(value buffer, value altBuffers);
		uint32_t GetID();
		void SetMaximized(bool maximized);
		void SetMinimized(bool minimized);
		bool GetMouseLock();
		void SetMouseLock(bool mouseLock);
		float GetOpacity();
		void SetOpacity(float opacity);
		bool SetResizable(bool resizable);
		double GetScale();
		bool GetTextInputEnabled();
		void SetTextInputEnabled(bool enabled);
		void SetTextInputRect(value rect);
		void SetTitle(const char *title);
		bool SetVisible(bool visible);
		bool SetVSyncMode(int mode);
		int GetX();
		int GetY();
		void Move(int x, int y);
		int Alert(int type, const char *message, const char *title, const char **buttons, int count);
		void Close();
		void ContextFlip();
		void ContextMakeCurrent();
		void Focus();
		void ReadPixels(ImageBuffer *buffer, Rectangle *rect);
		void WarpMouse(int x, int y);
	};

} // namespace lime

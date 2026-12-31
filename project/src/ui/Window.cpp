#include <app/Application.h>
#ifdef LIME_OPENGL
#include <bindings/opengl/OpenGLBindings.h>
#endif
#ifdef LIME_BGFX
#include <bindings/bgfx/BGFXBindings.h>
#endif
#include <cstring>
#include <system/System.h>
#include <ui/Window.h>
#include <vector>

namespace lime
{

	static SystemCursor currentCursor = DEFAULT;

	Window::Window(Application *application, int width, int height, int flags, const char *title)
	{
		context = 0;

		currentApplication = application;

		this->flags = flags;

#ifdef LIME_OPENGL
		int sdlWindowFlags = SDL_WINDOW_OPENGL;
#else
		int sdlWindowFlags = 0;
#endif

		if (flags & WINDOW_FLAG_FULLSCREEN)
			sdlWindowFlags |= SDL_WINDOW_FULLSCREEN;

		if (flags & WINDOW_FLAG_RESIZABLE)
			sdlWindowFlags |= SDL_WINDOW_RESIZABLE;

		if (flags & WINDOW_FLAG_TRANSPARENT)
			sdlWindowFlags |= SDL_WINDOW_TRANSPARENT;

		if (flags & WINDOW_FLAG_BORDERLESS)
			sdlWindowFlags |= SDL_WINDOW_BORDERLESS;

		if (flags & WINDOW_FLAG_ALLOW_HIGHDPI)
			sdlWindowFlags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;

		if (flags & WINDOW_FLAG_HIDDEN)
			sdlWindowFlags |= SDL_WINDOW_HIDDEN;

		if (flags & WINDOW_FLAG_MINIMIZED)
			sdlWindowFlags |= SDL_WINDOW_MINIMIZED;

		if (flags & WINDOW_FLAG_MAXIMIZED)
			sdlWindowFlags |= SDL_WINDOW_MAXIMIZED;

		if (flags & WINDOW_FLAG_ALWAYS_ON_TOP)
			sdlWindowFlags |= SDL_WINDOW_ALWAYS_ON_TOP;

#ifdef LIME_OPENGL_GLES2
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#endif

#ifdef LIME_OPENGL_GL
		// TODO: Use OpenGL 3.3 Core on Desktop
#endif

#ifdef LIME_OPENGL
		if (flags & WINDOW_FLAG_DEPTH_BUFFER)
		{
			SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 32 - ((flags & WINDOW_FLAG_STENCIL_BUFFER) ? 8 : 0));
		}

		if (flags & WINDOW_FLAG_STENCIL_BUFFER)
		{
			SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
		}

		if (flags & WINDOW_FLAG_ANTIALIASING_8X)
		{
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, true);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 8);
		}
		else if (flags & WINDOW_FLAG_ANTIALIASING_4X)
		{
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, true);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);
		}
		else if (flags & WINDOW_FLAG_ANTIALIASING_2X)
		{
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, true);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 2);
		}

		if (flags & WINDOW_FLAG_COLOR_DEPTH_32_BIT)
		{
			SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
			SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
			SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
			SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
		}
		else
		{
			SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 5);
			SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 6);
			SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 5);
		}
#endif

		SDL_PropertiesID props = SDL_CreateProperties();

		if (title && (*title))
		{
			SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, title);
		}

		SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, width);
		SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, height);
		SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER, sdlWindowFlags);

#ifdef LIME_BGFX
		SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN, true);
#endif

		sdlWindow = SDL_CreateWindowWithProperties(props);

		SDL_DestroyProperties(props);

		if (!sdlWindow && (flags & (WINDOW_FLAG_ANTIALIASING_2X | WINDOW_FLAG_ANTIALIASING_4X | WINDOW_FLAG_ANTIALIASING_8X)))
		{
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, false);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 0);

			sdlWindow = SDL_CreateWindow(title, width, height, sdlWindowFlags);
		}

		if (!sdlWindow)
		{
#if defined(IPHONE)
			printf("Could not create SDL Window: %s\n", SDL_GetError());
#else
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Could not create SDL Window", SDL_GetError(), NULL);
#endif

			return;
		}

		if (!CreateRenderer())
		{
			if (sdlWindow)
			{
				SDL_DestroyWindow(sdlWindow);
				sdlWindow = 0;
			}

#ifdef LIME_OPENGL
			if (context)
			{
				SDL_GL_DestroyContext(context);
				context = 0;
			}
#endif
		}
	}

	Window::~Window()
	{
		if (sdlWindow)
		{
			SDL_DestroyWindow(sdlWindow);
			sdlWindow = 0;
		}

#ifdef LIME_OPENGL
		if (context)
		{
			SDL_GL_DestroyContext(context);
			context = 0;
		}
#endif

#ifdef LIME_BGFX
		BGFXBindings::Shutdown();
#endif
	}

	bool Window::CreateRenderer()
	{
#ifdef LIME_OPENGL
		context = SDL_GL_CreateContext(sdlWindow);

		if (context && SDL_GL_MakeCurrent(sdlWindow, context))
		{
			SetVSyncMode((flags & WINDOW_FLAG_VSYNC) ? WINDOW_VSYNC_ON : WINDOW_VSYNC_OFF);

			OpenGLBindings::Init();

#if defined(IPHONE)
			SDL_PropertiesID props = SDL_GetWindowProperties(sdlWindow);
			OpenGLBindings::defaultFramebuffer = (int)SDL_GetNumberProperty(props, SDL_PROP_WINDOW_UIKIT_OPENGL_FRAMEBUFFER_NUMBER, 0);
			OpenGLBindings::defaultRenderbuffer = (int)SDL_GetNumberProperty(props, SDL_PROP_WINDOW_UIKIT_OPENGL_RENDERBUFFER_NUMBER, 0);
#endif

			currentApplication->RegisterWindow(this);

			return true;
		}
		else
		{
#if defined(IPHONE)
			printf("Could not create SDL GL Context: %s\n", SDL_GetError());
#else
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Could not create SDL GL Context", SDL_GetError(), sdlWindow);
#endif

			return false;
		}
#endif

#ifdef LIME_BGFX
		if (BGFXBindings::Init(sdlWindow))
		{
			currentApplication->RegisterWindow(this);

			return true;
		}
		else
		{
#if defined(IPHONE)
			printf("Could not initialize BGFX backend: %s\n", SDL_GetError());
#else
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Could not initialize BGFX backend", SDL_GetError(), sdlWindow);
#endif

			return false;
		}
#endif

		return false;
	}

	int Window::Alert(int type, const char *message, const char *title, const char **buttons, int count)
	{
		SDL_MessageBoxFlags flags = SDL_MESSAGEBOX_BUTTONS_LEFT_TO_RIGHT;

		switch (type)
		{
			case 0:
				flags |= SDL_MESSAGEBOX_ERROR;
				break;

			case 1:
				flags |= SDL_MESSAGEBOX_WARNING;
				break;

			case 2:
				flags |= SDL_MESSAGEBOX_INFORMATION;
				break;
		}

		SDL_MessageBoxData data;
		SDL_zero(data);
		data.flags = flags;
		data.title = title;
		data.message = message;
		data.window = sdlWindow;

		std::vector<SDL_MessageBoxButtonData> sdlButtons;

		sdlButtons.reserve(count);

		if (count == 1)
		{
			SDL_MessageBoxButtonData button;
			button.flags = SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT;
			button.buttonID = 0;
			button.text = buttons[0];
			sdlButtons.push_back(button);
		}
		else
		{
			for (int i = 0; i < count; ++i)
			{
				SDL_MessageBoxButtonData button;
				SDL_zero(button);
				button.buttonID = i;
				button.text = buttons[i];
				sdlButtons.push_back(button);
			}
		}

		data.numbuttons = sdlButtons.size();
		data.buttons = sdlButtons.data();

		int buttonID;

		if (!SDL_ShowMessageBox(&data, &buttonID))
		{
			buttonID = -1;
		}

		return buttonID;
	}

	bool Window::SetVSyncMode(int mode)
	{
		return SDL_GL_SetSwapInterval(mode);
	}

	void Window::Close()
	{
		if (sdlWindow)
		{
			SDL_DestroyWindow(sdlWindow);
			sdlWindow = 0;
		}
	}

	bool Window::SetVisible(bool visible)
	{
		if (visible)
		{
			SDL_ShowWindow(sdlWindow);
		}
		else
		{
			SDL_HideWindow(sdlWindow);
		}

		return !(SDL_GetWindowFlags(sdlWindow) & SDL_WINDOW_HIDDEN);
	}

	void Window::ContextFlip()
	{
		if (context)
		{
			SDL_GL_SwapWindow(sdlWindow);
		}
	}

	void Window::ContextMakeCurrent()
	{
		if (sdlWindow && context)
		{
			SDL_GL_MakeCurrent(sdlWindow, context);
		}
	}

	void Window::Focus()
	{
		SDL_RaiseWindow(sdlWindow);
	}

	void *Window::GetHandle()
	{
		SDL_PropertiesID props = SDL_GetWindowProperties(sdlWindow);

#if defined(SDL_VIDEO_DRIVER_WINDOWS)
		void *hwnd = nullptr;
		SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, &hwnd);
		return hwnd;
#elif defined(SDL_VIDEO_DRIVER_X11)
		unsigned long x11win = 0;
		SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, &x11win);
		return (void *)(uintptr_t)x11win;
#elif defined(SDL_VIDEO_DRIVER_WAYLAND)
		void *wlSurface = nullptr;
		SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, &wlSurface);
		return wlSurface;
#elif defined(SDL_VIDEO_DRIVER_ANDROID)
		void *native = nullptr;
		SDL_GetPointerProperty(props, SDL_PROP_WINDOW_ANDROID_WINDOW_POINTER, &native);
		return native;
#elif defined(SDL_VIDEO_DRIVER_COCOA)
		void *cocoa = nullptr;
		SDL_GetPointerProperty(props, SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, &cocoa);
		return cocoa;
#else
		return nullptr;
#endif
	}

	void *Window::GetContext()
	{
		return context;
	}

	int Window::GetDisplay()
	{
		return SDL_GetDisplayForWindow(sdlWindow);
	}

	void Window::GetDisplayMode(DisplayMode *displayMode)
	{
		const SDL_DisplayMode *mode = SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(sdlWindow));

		displayMode->width = mode->w;
		displayMode->height = mode->h;

		switch (mode->format)
		{
			case SDL_PIXELFORMAT_ARGB8888:

				displayMode->pixelFormat = ARGB32;
				break;

			case SDL_PIXELFORMAT_BGRA8888:
			case SDL_PIXELFORMAT_BGRX8888:

				displayMode->pixelFormat = BGRA32;
				break;

			default:

				displayMode->pixelFormat = RGBA32;
		}

		displayMode->refreshRate = mode->refresh_rate;
	}

	int Window::GetHeight()
	{
		int width;
		int height;

#ifndef IPHONE
		SDL_GetWindowSize(sdlWindow, &width, &height);
#else
		SDL_GetWindowSizeInPixels(sdlWindow, &width, &height);
#endif

		return height;
	}

	uint32_t Window::GetID()
	{
		return SDL_GetWindowID(sdlWindow);
	}

	bool Window::GetMouseLock()
	{
		return SDL_GetWindowRelativeMouseMode(sdlWindow);
	}

	float Window::GetOpacity()
	{
		return SDL_GetWindowOpacity(sdlWindow);
	}

	double Window::GetScale()
	{
#ifndef IPHONE
		return SDL_GetWindowPixelDensity(sdlWindow);
#else
		return 1;
#endif
	}

	double Window::GetDisplayScale()
	{
		return SDL_GetWindowDisplayScale(sdlWindow);
	}

	bool Window::GetTextInputEnabled()
	{
		return SDL_TextInputActive(sdlWindow);
	}

	int Window::GetWidth()
	{
		int width;
		int height;

#ifndef IPHONE
		SDL_GetWindowSize(sdlWindow, &width, &height);
#else
		SDL_GetWindowSizeInPixels(sdlWindow, &width, &height);
#endif

		return width;
	}

	int Window::GetX()
	{
		int x;
		int y;

		SDL_GetWindowPosition(sdlWindow, &x, &y);

		return x;
	}

	int Window::GetY()
	{
		int x;
		int y;

		SDL_GetWindowPosition(sdlWindow, &x, &y);

		return y;
	}

	void Window::Move(int x, int y)
	{
		SDL_SetWindowPosition(sdlWindow, x, y);
	}

	void Window::ReadPixels(ImageBuffer *buffer, Rectangle *rect)
	{
		if (context)
		{
			// TODO
		}
	}

	void Window::Resize(int width, int height)
	{
		SDL_SetWindowSize(sdlWindow, width, height);
	}

	void Window::SetMinimumSize(int width, int height)
	{
		SDL_SetWindowMinimumSize(sdlWindow, width, height);
	}

	void Window::SetMaximumSize(int width, int height)
	{
		SDL_SetWindowMaximumSize(sdlWindow, width, height);
	}

	bool Window::SetBorderless(bool borderless)
	{
		SDL_SetWindowBordered(sdlWindow, !borderless);
		return borderless;
	}

	void Window::SetCursor(SystemCursor cursor)
	{
		if (cursor != currentCursor)
		{
			if (currentCursor == HIDDEN)
			{
				SDL_ShowCursor();
			}

			switch (cursor)
			{
				case HIDDEN:

					SDL_HideCursor();
					break;

				default:

					SDL_SetCursor((SDL_Cursor *)Cursor::GetSystemCursor(cursor));
					break;
			}

			currentCursor = cursor;
		}
	}

	void Window::SetDisplayMode(DisplayMode *displayMode)
	{
		SDL_PixelFormat pixelFormat;

		switch (displayMode->pixelFormat)
		{
			case ARGB32:

				pixelFormat = SDL_PIXELFORMAT_ARGB8888;
				break;

			case BGRA32:

				pixelFormat = SDL_PIXELFORMAT_BGRA8888;
				break;

			default:

				pixelFormat = SDL_PIXELFORMAT_RGBA8888;
		}

		SDL_DisplayMode mode = {static_cast<SDL_DisplayID>(GetDisplay()), pixelFormat, displayMode->width, displayMode->height, (float)(SDL_GetDesktopDisplayMode(1)->pixel_density), (float)(displayMode->refreshRate), 0, 0};

		if (SDL_SetWindowFullscreenMode(sdlWindow, &mode))
		{
			if (SDL_GetWindowFlags(sdlWindow) & SDL_WINDOW_FULLSCREEN)
			{
				SDL_SetWindowFullscreen(sdlWindow, true);
			}
		}
	}

	bool Window::SetFullscreen(bool fullscreen)
	{
		SDL_SetWindowFullscreen(sdlWindow, fullscreen);
		return fullscreen;
	}

	void Window::SetIcon(ImageBuffer *imageBuffer)
	{
		SDL_PixelFormat format = SDL_GetPixelFormatForMasks(imageBuffer->bitsPerPixel, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000);

		SDL_Surface *surface = SDL_CreateSurfaceFrom(imageBuffer->width, imageBuffer->height, format, imageBuffer->data->buffer->b, imageBuffer->Stride());

		if (surface)
		{
			SDL_SetWindowIcon(sdlWindow, surface);
			SDL_DestroySurface(surface);
		}
	}

	void Window::SetIconWithAlternatives(ImageBuffer *mainImage, ImageBuffer **altImages, int count)
	{
		SDL_PixelFormat mainFormat = SDL_GetPixelFormatForMasks(mainImage->bitsPerPixel, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000);
		SDL_Surface *mainSurface = SDL_CreateSurfaceFrom(mainImage->width, mainImage->height, mainFormat, mainImage->data->buffer->b, mainImage->Stride());


		if (mainSurface)
		{
			for (int i = 0; i < count; ++i)
			{
				SDL_PixelFormat altFormat = SDL_GetPixelFormatForMasks(altImages[i]->bitsPerPixel, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000);
				SDL_Surface *altSurface = SDL_CreateSurfaceFrom(altImages[i]->width, altImages[i]->height, altFormat, altImages[i]->data->buffer->b, altImages[i]->Stride());

				if (altSurface)
				{
					SDL_AddSurfaceAlternateImage(mainSurface, altSurface);
					SDL_DestroySurface(altSurface);
				}
			}

			SDL_SetWindowIcon(sdlWindow, mainSurface);
			SDL_DestroySurface(mainSurface);
		}
	}

	bool Window::SetMaximized(bool maximized)
	{
		if (maximized)
		{
			SDL_MaximizeWindow(sdlWindow);
		}
		else
		{
			SDL_RestoreWindow(sdlWindow);
		}

		return maximized;
	}

	bool Window::SetMinimized(bool minimized)
	{
		if (minimized)
		{
			SDL_MinimizeWindow(sdlWindow);
		}
		else
		{
			SDL_RestoreWindow(sdlWindow);
		}

		return minimized;
	}

	void Window::SetMouseLock(bool mouseLock)
	{
		if (mouseLock)
		{
			SDL_SetWindowRelativeMouseMode(sdlWindow, true);
		}
		else
		{
			SDL_SetWindowRelativeMouseMode(sdlWindow, false);
		}
	}

	void Window::SetOpacity(float opacity)
	{
		SDL_SetWindowOpacity(sdlWindow, opacity);
	}

	bool Window::SetResizable(bool resizable)
	{
		if (resizable)
		{
			SDL_SetWindowResizable(sdlWindow, true);
		}
		else
		{
			SDL_SetWindowResizable(sdlWindow, false);
		}

		return (SDL_GetWindowFlags(sdlWindow) & SDL_WINDOW_RESIZABLE);
	}

	void Window::SetTextInputEnabled(bool enabled)
	{
		if (enabled)
		{
			SDL_StartTextInput(sdlWindow);
		}
		else
		{
			SDL_StopTextInput(sdlWindow);
		}
	}

	void Window::SetTextInputRect(Rectangle *rect)
	{
		SDL_Rect bounds = {0, 0, 0, 0};

		if (rect)
		{
			bounds.x = rect->x;
			bounds.y = rect->y;
			bounds.w = rect->width;
			bounds.h = rect->height;
		}

		SDL_SetTextInputArea(sdlWindow, &bounds, 0);
	}

	const char *Window::SetTitle(const char *title)
	{
		SDL_SetWindowTitle(sdlWindow, title);

		return title;
	}

	bool Window::SetAlwaysOnTop(bool alwaysOnTop)
	{
		SDL_SetWindowAlwaysOnTop(sdlWindow, alwaysOnTop);

		return alwaysOnTop;
	}

	void Window::WarpMouse(int x, int y)
	{
		SDL_WarpMouseInWindow(sdlWindow, x, y);
	}

} // namespace lime

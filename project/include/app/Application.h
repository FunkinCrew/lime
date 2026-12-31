#pragma once

#include <SDL3/SDL.h>
#include <system/CFFI.h>
#include <ui/Window.h>

namespace lime
{

	class Window;

	class Application
	{
	  public:
		Application();

		void Init();
		int Exec();
		bool Update();
		int Quit();
		int Alert(int type, value message, value title, value buttons);
		void SetFrameRate(double frameRate);
		void RegisterWindow(Window *window);

	  private:
		void HandleEvent(SDL_Event *event);
		void ProcessClipboardEvent(SDL_Event *event);
		void ProcessDropEvent(SDL_Event *event);
		void ProcessGamepadEvent(SDL_Event *event);
		void ProcessJoystickEvent(SDL_Event *event);
		void ProcessKeyEvent(SDL_Event *event);
		void ProcessMouseEvent(SDL_Event *event);
		void ProcessSensorEvent(SDL_Event *event);
		void ProcessTextEvent(SDL_Event *event);
		void ProcessTouchEvent(SDL_Event *event);
		void ProcessWindowEvent(SDL_Event *event);

		void RenderFrame();
		void FramePacer();

		static bool HandleAppLifecycleEvent(void *userdata, SDL_Event *event);
#if defined(HX_WINDOWS) || defined(HX_MACOS) || defined(HX_LINUX)
		static bool HandleEventWatcher(void *userdata, SDL_Event *event);
#endif
#ifdef IPHONE
		static void HandleAppAnimationCallback(void *userdata);
#endif

		static Application *currentApplication;

#ifdef IPHONE
		static Window *currentWindow;
#endif
	};

} // namespace lime

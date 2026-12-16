package lime._internal.backend.native;

import haxe.Int64;
import haxe.Timer;

import lime._internal.backend.native.NativeCFFI;
import lime.app.Application;
import lime.graphics.opengl.GL;
import lime.graphics.OpenGLRenderContext;
import lime.graphics.RenderContext;
import lime.math.Rectangle;
import lime.media.AudioManager;
import lime.system.CFFI;
import lime.system.Clipboard;
import lime.system.Display;
import lime.system.DisplayMode;
import lime.system.JNI;
import lime.system.Orientation;
import lime.system.Theme;
import lime.system.Sensor;
import lime.system.SensorType;
import lime.system.System;
import lime.text.Font;
import lime.ui.Gamepad;
import lime.ui.Gesture;
import lime.ui.Joystick;
import lime.ui.JoystickHatPosition;
import lime.ui.KeyCode;
import lime.ui.KeyModifier;
import lime.ui.Touch;
import lime.ui.Window;
import lime.utils.Bytes;
import lime.utils.DroppedFile;

@:access(haxe.Timer)
@:access(lime._internal.backend.native.NativeCFFI)
@:access(lime._internal.backend.native.NativeOpenGLRenderContext)
@:access(lime._internal.backend.native.NativeWindow)
@:access(lime.app.Application)
@:access(lime.graphics.opengl.GL)
@:access(lime.graphics.OpenGLRenderContext)
@:access(lime.graphics.Renderer)
@:access(lime.system.Clipboard)
@:access(lime.system.Sensor)
@:access(lime.ui.Gamepad)
@:access(lime.ui.Joystick)
@:access(lime.ui.Window)
@:access(lime.utils.DroppedFile)
class NativeApplication
{
	private var applicationEventInfo = new ApplicationEventInfo();
	private var clipboardEventInfo = new ClipboardEventInfo();
	private var currentTouches = new Map<Int, Touch>();
	private var dropEventInfo = new DropEventInfo();
	private var gamepadEventInfo = new GamepadEventInfo();
	private var joystickEventInfo = new JoystickEventInfo();
	private var keyEventInfo = new KeyEventInfo();
	private var orientationEventInfo = new OrientationEventInfo();
	private var mouseEventInfo = new MouseEventInfo();
	private var renderEventInfo = new RenderEventInfo();
	private var sensorEventInfo = new SensorEventInfo();
	private var textEventInfo = new TextEventInfo();
	private var touchEventInfo = new TouchEventInfo();
	private var gestureEventInfo = new GestureEventInfo();
	private var currentGesture = new Gesture();
	private var unusedTouchesPool = new List<Touch>();
	private var windowEventInfo = new WindowEventInfo();

	public var handle:Dynamic;

	private var pauseTimer:Float;
	private var parent:Application;
	private var toggleFullscreen:Bool;

	private static function __init__()
	{
		#if (lime_cffi && !macro)
		var init = NativeCFFI;
		#end
	}

	public function new(parent:Application):Void
	{
		this.parent = parent;
		pauseTimer = -1;
		toggleFullscreen = true;

		#if (!macro && lime_cffi)
		handle = NativeCFFI.lime_application_create();
		#end

		#if (!macro && lime_cffi && macos)
		Sys.setCwd(System.applicationDirectory);
		#end

		Font.init();

		AudioManager.init();

		#if (!macro && lime_cffi && (ios || android))
		Sensor.registerSensor(SensorType.ACCEL, NativeCFFI.lime_system_get_first_accelerometer_sensor_id());
		Sensor.registerSensor(SensorType.GYRO, NativeCFFI.lime_system_get_first_gyroscope_sensor_id());
		#end
	}

	private function advanceTimer():Void
	{
		#if (lime_cffi && !macro)
		if (pauseTimer > -1)
		{
			var offset = System.getTimer() - pauseTimer;
			for (timer in Timer.sRunningTimers)
			{
				if (timer.mRunning)
					timer.mFireAt += offset;
			}
			pauseTimer = -1;
		}
		#end
	}

	public function exec():Int
	{
		#if !macro
		#if lime_cffi
		NativeCFFI.lime_application_event_manager_register(handleApplicationEvent, applicationEventInfo);
		NativeCFFI.lime_clipboard_event_manager_register(handleClipboardEvent, clipboardEventInfo);
		NativeCFFI.lime_drop_event_manager_register(handleDropEvent, dropEventInfo);
		NativeCFFI.lime_gamepad_event_manager_register(handleGamepadEvent, gamepadEventInfo);
		NativeCFFI.lime_joystick_event_manager_register(handleJoystickEvent, joystickEventInfo);
		NativeCFFI.lime_key_event_manager_register(handleKeyEvent, keyEventInfo);
		NativeCFFI.lime_mouse_event_manager_register(handleMouseEvent, mouseEventInfo);
		NativeCFFI.lime_render_event_manager_register(handleRenderEvent, renderEventInfo);
		NativeCFFI.lime_sensor_event_manager_register(handleSensorEvent, sensorEventInfo);
		NativeCFFI.lime_text_event_manager_register(handleTextEvent, textEventInfo);
		NativeCFFI.lime_touch_event_manager_register(handleTouchEvent, touchEventInfo);
		NativeCFFI.lime_gesture_event_manager_register(handleGestureEvent, gestureEventInfo);
		NativeCFFI.lime_window_event_manager_register(handleWindowEvent, windowEventInfo);
		#if (ios || android)
		NativeCFFI.lime_orientation_event_manager_register(handleOrientationEvent, orientationEventInfo);
		#end
		#end

		#if lime_cffi
		var result = NativeCFFI.lime_application_exec(handle);

		#if !ios
		parent.onExit.dispatch(result);
		#end

		return result;
		#end
		#end

		return 0;
	}

	public function alert(type:lime.ui.MessageBoxType, message:String, title:String, buttons:Array<String>):Int
	{
		if (handle != null)
		{
			#if (!macro && lime_cffi)
			if (buttons == null || buttons.length <= 0)
			{
				buttons = ["OK"];
			}
			return NativeCFFI.lime_application_alert(handle, type, message, title, buttons);
			#end
		}

		return -1;
	}

	public function exit():Void
	{
		AudioManager.shutdown();

		Font.shutdown();

		#if (!macro && lime_cffi)
		NativeCFFI.lime_application_quit(handle);
		#end
	}

	public function getDeviceOrientation():Orientation
	{
		return UNKNOWN;
	}

	private function handleApplicationEvent():Void
	{
		switch (applicationEventInfo.type)
		{
			case THEME_CHANGE:
				parent.onThemeChange.dispatch();

			case UPDATE:
				updateTimer();

				parent.onUpdate.dispatch(applicationEventInfo.deltaTime);

				#if (!macro && HXCPP_TRACY)
				cpp.vm.tracy.TracyProfiler.frameMark();
				#end

			default:
		}
	}

	private function handleClipboardEvent():Void
	{
		Clipboard.__update();
	}

	private function handleDropEvent():Void
	{
		var window = parent.__windowByID.get(dropEventInfo.windowID);

		#if mobile
		if (window == null)
		{
			window = parent.window;
		}
		#end

		if (window != null)
		{
			switch (dropEventInfo.type)
			{
				case DROP_FILE:
					window.onDropFile.dispatch(new DroppedFile(dropEventInfo.data), dropEventInfo.source, dropEventInfo.x, dropEventInfo.y);
				case DROP_TEXT:
					window.onDropText.dispatch(dropEventInfo.data, dropEventInfo.source, dropEventInfo.x, dropEventInfo.y);
				case DROP_BEGIN:
					window.onDropBegin.dispatch();
				case DROP_COMPLETE:
					window.onDropComplete.dispatch(dropEventInfo.x, dropEventInfo.y);
				case DROP_POSITION:
					window.onDropPosition.dispatch(dropEventInfo.x, dropEventInfo.y);
			}
		}
	}

	private function handleGamepadEvent():Void
	{
		switch (gamepadEventInfo.type)
		{
			case AXIS_MOVE:
				var gamepad = Gamepad.devices.get(gamepadEventInfo.id);
				if (gamepad != null)
				{
					gamepad.onAxisMove.dispatch(gamepadEventInfo.axis, gamepadEventInfo.axisValue);
					gamepad.onAxisMovePrecise.dispatch(gamepadEventInfo.axis, gamepadEventInfo.axisValue, Int64.fromFloat(gamepadEventInfo.timestamp));
				}

			case BUTTON_DOWN:
				var gamepad = Gamepad.devices.get(gamepadEventInfo.id);
				if (gamepad != null)
				{
					gamepad.onButtonDown.dispatch(gamepadEventInfo.button);
					gamepad.onButtonDownPrecise.dispatch(gamepadEventInfo.button, Int64.fromFloat(gamepadEventInfo.timestamp));
				}

			case BUTTON_UP:
				var gamepad = Gamepad.devices.get(gamepadEventInfo.id);
				if (gamepad != null)
				{
					gamepad.onButtonUp.dispatch(gamepadEventInfo.button);
					gamepad.onButtonUpPrecise.dispatch(gamepadEventInfo.button, Int64.fromFloat(gamepadEventInfo.timestamp));
				}

			case CONNECT:
				Gamepad.__connect(gamepadEventInfo.id);

			case DISCONNECT:
				Gamepad.__disconnect(gamepadEventInfo.id);

			case SENSOR_UPDATE:
				var gamepad = Gamepad.devices.get(gamepadEventInfo.id);
				if (gamepad != null)
				{
					gamepad.onSensorUpdate.dispatch(gamepadEventInfo.sensor, gamepadEventInfo.sensorX, gamepadEventInfo.sensorY, gamepadEventInfo.sensorZ,
						Int64.fromFloat(gamepadEventInfo.sensorTimestamp));
				}
		}
	}

	private function handleJoystickEvent():Void
	{
		switch (joystickEventInfo.type)
		{
			case AXIS_MOVE:
				var joystick = Joystick.devices.get(joystickEventInfo.id);
				if (joystick != null)
					joystick.onAxisMove.dispatch(joystickEventInfo.index, joystickEventInfo.x);

			case HAT_MOVE:
				var joystick = Joystick.devices.get(joystickEventInfo.id);
				if (joystick != null)
					joystick.onHatMove.dispatch(joystickEventInfo.index, joystickEventInfo.eventValue);

			case BUTTON_DOWN:
				var joystick = Joystick.devices.get(joystickEventInfo.id);
				if (joystick != null)
					joystick.onButtonDown.dispatch(joystickEventInfo.index);

			case BUTTON_UP:
				var joystick = Joystick.devices.get(joystickEventInfo.id);
				if (joystick != null)
					joystick.onButtonUp.dispatch(joystickEventInfo.index);

			case CONNECT:
				Joystick.__connect(joystickEventInfo.id);

			case DISCONNECT:
				Joystick.__disconnect(joystickEventInfo.id);

			case SENSOR_UPDATE:
				var joystick = Joystick.devices.get(joystickEventInfo.id);
				if (joystick != null)
				{
					joystick.onSensorUpdate.dispatch(joystickEventInfo.sensor, joystickEventInfo.sensorX, joystickEventInfo.sensorY,
						joystickEventInfo.sensorZ, Int64.fromFloat(joystickEventInfo.sensorTimestamp));
				}
		}
	}

	private function handleKeyEvent():Void
	{
		var window = parent.__windowByID.get(keyEventInfo.windowID);

		#if mobile
		if (window == null)
		{
			window = parent.window;
		}
		#end

		if (window != null)
		{
			var type:KeyEventType = keyEventInfo.type;
			var int32:Float = keyEventInfo.keyCode;
			var keyCode:KeyCode = Std.int(int32);
			var modifier:KeyModifier = keyEventInfo.modifier;
			var timestamp:Int64 = Int64.fromFloat(keyEventInfo.timestamp);

			switch (type)
			{
				case KEY_DOWN:
					window.onKeyDown.dispatch(keyCode, modifier);
					window.onKeyDownPrecise.dispatch(keyCode, modifier, timestamp);

				case KEY_UP:
					window.onKeyUp.dispatch(keyCode, modifier);
					window.onKeyUpPrecise.dispatch(keyCode, modifier, timestamp);
			}

			#if (windows || linux)
			if (keyCode == RETURN)
			{
				if (type == KEY_DOWN)
				{
					if (toggleFullscreen && modifier.altKey && (!modifier.ctrlKey && !modifier.shiftKey && !modifier.metaKey))
					{
						toggleFullscreen = false;

						if (!window.onKeyDown.canceled)
						{
							window.fullscreen = !window.fullscreen;
						}
					}
				}
				else
				{
					toggleFullscreen = true;
				}
			}
			#elseif android
			if (keyCode == APP_CONTROL_BACK && modifier == KeyModifier.NONE && type == KEY_UP && !window.onKeyUp.canceled)
			{
				var mainActivity = JNI.createStaticField("org/haxe/extension/Extension", "mainActivity", "Landroid/app/Activity;");
				var moveTaskToBack = JNI.createMemberMethod("android/app/Activity", "moveTaskToBack", "(Z)Z");

				moveTaskToBack(mainActivity.get(), true);
			}
			#end
		}
	}

	private function handleMouseEvent():Void
	{
		var window = parent.__windowByID.get(mouseEventInfo.windowID);

		#if mobile
		if (window == null)
		{
			window = parent.window;
		}
		#end

		if (window != null)
		{
			switch (mouseEventInfo.type)
			{
				case MOUSE_DOWN:
					window.clickCount = mouseEventInfo.clickCount;
					window.onMouseDown.dispatch(mouseEventInfo.x, mouseEventInfo.y, mouseEventInfo.button);
					window.clickCount = 0;

				case MOUSE_UP:
					window.clickCount = mouseEventInfo.clickCount;
					window.onMouseUp.dispatch(mouseEventInfo.x, mouseEventInfo.y, mouseEventInfo.button);
					window.clickCount = 0;

				case MOUSE_MOVE:
					window.onMouseMove.dispatch(mouseEventInfo.x, mouseEventInfo.y);
					window.onMouseMoveRelative.dispatch(mouseEventInfo.movementX, mouseEventInfo.movementY);

				case MOUSE_WHEEL:
					window.onMouseWheel.dispatch(mouseEventInfo.x, mouseEventInfo.y, UNKNOWN);

				default:
			}
		}
	}

	private function handleOrientationEvent():Void
	{
		var orientation:Orientation = cast orientationEventInfo.orientation;
		var display = orientationEventInfo.display;
		switch (orientationEventInfo.type)
		{
			case DISPLAY_ORIENTATION_CHANGE:
				parent.onDisplayOrientationChange.dispatch(display, orientation);
			case DEVICE_ORIENTATION_CHANGE:
				parent.onDeviceOrientationChange.dispatch(orientation);
		}
	}

	private function handleRenderEvent():Void
	{
		// TODO: Allow windows to render independently

		for (window in parent.__windows)
		{
			if (window == null)
				continue;

			// parent.renderer = renderer;

			switch (renderEventInfo.type)
			{
				case RENDER:
					if (window.context != null)
					{
						window.__backend.render();
						window.onRender.dispatch(window.context);

						if (!window.onRender.canceled)
						{
							window.__backend.contextFlip();
						}
					}

				case RENDER_CONTEXT_LOST:
					if (window.context != null)
					{
						switch (window.context.type)
						{
							case OPENGL, OPENGLES, WEBGL:
								#if (lime_cffi && (lime_opengl || lime_opengles))
								var gl = window.context.gl;
								(gl : NativeOpenGLRenderContext).__contextLost();
								if (GL.context == gl)
									GL.context = null;
								#end

							default:
						}

						window.context = null;
						window.onRenderContextLost.dispatch();
					}

				case RENDER_CONTEXT_RESTORED:
					window.onRenderContextRestored.dispatch(window.context);
			}
		}
	}

	private function handleSensorEvent():Void
	{
		var sensor = Sensor.__sensorByID.get(sensorEventInfo.id);

		if (sensor != null)
		{
			sensor.onUpdate.dispatch(sensorEventInfo.x, sensorEventInfo.y, sensorEventInfo.z);
		}
	}

	private function handleTextEvent():Void
	{
		var window = parent.__windowByID.get(textEventInfo.windowID);

		#if mobile
		if (window == null)
		{
			window = parent.window;
		}
		#end

		if (window != null)
		{
			switch (textEventInfo.type)
			{
				case TEXT_INPUT:
					window.onTextInput.dispatch(textEventInfo.text);

				case TEXT_EDIT:
					window.onTextEdit.dispatch(textEventInfo.text, textEventInfo.start, textEventInfo.length);

				default:
			}
		}
	}

	private function handleTouchEvent():Void
	{
		var timestamp:Int64 = Int64.fromFloat(touchEventInfo.timestamp);

		switch (touchEventInfo.type)
		{
			case TOUCH_START:
				var touch = unusedTouchesPool.pop();

				if (touch == null)
				{
					touch = new Touch(touchEventInfo.x, touchEventInfo.y, touchEventInfo.id, touchEventInfo.dx, touchEventInfo.dy, touchEventInfo.pressure,
						touchEventInfo.device, timestamp);
				}
				else
				{
					touch.x = touchEventInfo.x;
					touch.y = touchEventInfo.y;
					touch.id = touchEventInfo.id;
					touch.dx = touchEventInfo.dx;
					touch.dy = touchEventInfo.dy;
					touch.pressure = touchEventInfo.pressure;
					touch.device = touchEventInfo.device;
					touch.timestamp = timestamp;
				}

				currentTouches.set(touch.id, touch);

				Touch.onStart.dispatch(touch);

			case TOUCH_END:
				var touch = currentTouches.get(touchEventInfo.id);

				if (touch != null)
				{
					touch.x = touchEventInfo.x;
					touch.y = touchEventInfo.y;
					touch.dx = touchEventInfo.dx;
					touch.dy = touchEventInfo.dy;
					touch.pressure = touchEventInfo.pressure;
					touch.timestamp = timestamp;

					Touch.onEnd.dispatch(touch);

					currentTouches.remove(touchEventInfo.id);
					unusedTouchesPool.add(touch);
				}

			case TOUCH_MOVE:
				var touch = currentTouches.get(touchEventInfo.id);

				if (touch != null)
				{
					touch.x = touchEventInfo.x;
					touch.y = touchEventInfo.y;
					touch.dx = touchEventInfo.dx;
					touch.dy = touchEventInfo.dy;
					touch.pressure = touchEventInfo.pressure;
					touch.timestamp = timestamp;

					Touch.onMove.dispatch(touch);
				}

			default:
		}
	}

	private function handleGestureEvent():Void
	{
		currentGesture.x = gestureEventInfo.x;
		currentGesture.y = gestureEventInfo.y;
		currentGesture.magnification = gestureEventInfo.magnification;
		currentGesture.rotation = gestureEventInfo.rotation;
		currentGesture.panTranslationX = gestureEventInfo.panTranslationX;
		currentGesture.panTranslationY = gestureEventInfo.panTranslationY;
		currentGesture.panVelocityX = gestureEventInfo.panVelocityX;
		currentGesture.panVelocityY = gestureEventInfo.panVelocityY;
		currentGesture.scrollX = gestureEventInfo.scrollX;
		currentGesture.scrollY = gestureEventInfo.scrollY;
		currentGesture.momentumScrollX = gestureEventInfo.momentumScrollX;
		currentGesture.momentumScrollY = gestureEventInfo.momentumScrollY;

		switch (gestureEventInfo.state)
		{
			case GESTURE_START:
				currentGesture.clear();

			case GESTURE_MOVE:
				if (currentGesture.type == UNSPECIFIED)
				{
					if (Math.abs(gestureEventInfo.magnification) > 0.1)
					{
						currentGesture.type = GestureType.MAGNIFICATION;
					}

					if (Math.abs(gestureEventInfo.rotation) > 0.01)
					{
						currentGesture.type = GestureType.ROTATION;
					}

					if (Math.abs(gestureEventInfo.panTranslationX) > 0.1 || Math.abs(gestureEventInfo.panTranslationY) > 0.1)
					{
						currentGesture.type = GestureType.PAN;
					}

					if (gestureEventInfo.scrollX != 0 || gestureEventInfo.scrollY != 0)
					{
						currentGesture.type = GestureType.SCROLL;
					}

					if (gestureEventInfo.momentumScrollX != 0 || gestureEventInfo.momentumScrollY != 0)
					{
						currentGesture.type = GestureType.MOMENTUMSCROLL;
					}

					if (currentGesture.type != UNSPECIFIED)
					{
						Gesture.onStart.dispatch(currentGesture);
					}
				}
				else
				{
					Gesture.onMove.dispatch(currentGesture);
				}
			case GESTURE_END:
				if (currentGesture.type != UNSPECIFIED)
				{
					Gesture.onEnd.dispatch(currentGesture);
				}

				currentGesture.clear();

			case GESTURE_CANCEL:
				if (currentGesture.type != UNSPECIFIED)
				{
					Gesture.onCancel.dispatch(currentGesture);
				}

				currentGesture.clear();
		}
	}

	private function handleWindowEvent():Void
	{
		var window = parent.__windowByID.get(windowEventInfo.windowID);

		#if mobile
		if (window == null)
		{
			window = parent.window;
		}
		#end

		if (window != null)
		{
			switch (windowEventInfo.type)
			{
				case WINDOW_ACTIVATE:
					advanceTimer();
					AudioManager.onActivate();
					window.onActivate.dispatch();

				case WINDOW_CLOSE:
					window.close();

				case WINDOW_DEACTIVATE:
					window.onDeactivate.dispatch();
					AudioManager.onDeactivate();
					pauseTimer = System.getTimer();

				case WINDOW_ENTER:
					window.onEnter.dispatch();

				case WINDOW_EXPOSE:
					window.onExpose.dispatch();

				case WINDOW_FOCUS_IN:
					window.onFocusIn.dispatch();

				case WINDOW_FOCUS_OUT:
					window.onFocusOut.dispatch();

				case WINDOW_LEAVE:
					window.onLeave.dispatch();

				case WINDOW_MAXIMIZE:
					window.__maximized = true;
					window.__fullscreen = false;
					window.__minimized = false;
					window.onMaximize.dispatch();

				case WINDOW_MINIMIZE:
					window.__minimized = true;
					window.__maximized = false;
					window.__fullscreen = false;
					window.onMinimize.dispatch();

				case WINDOW_MOVE:
					window.__x = windowEventInfo.x;
					window.__y = windowEventInfo.y;
					window.onMove.dispatch(windowEventInfo.x, windowEventInfo.y);

				case WINDOW_RESIZE:
					window.__width = windowEventInfo.width;
					window.__height = windowEventInfo.height;
					window.onResize.dispatch(windowEventInfo.width, windowEventInfo.height);

				case WINDOW_SCALE_CHANGED:
					#if (lime_cffi && !macro)
					final oldScale:Float = window.__displayScale;

					window.__displayScale = NativeCFFI.lime_window_get_display_scale(window.__backend.handle);

					final newScale:Float = window.__displayScale;

					if (newScale != 0)
					{
						#if !mobile
						final scaleRatio:Float = newScale / oldScale;

						window.resize(Math.floor(windowEventInfo.width * scaleRatio), Math.floor(windowEventInfo.height * scaleRatio));
						#end

						window.onDisplayScaleChange.dispatch(newScale, oldScale);
					}
					#end

				case WINDOW_RESTORE:
					window.__fullscreen = false;
					window.__minimized = false;
					window.onRestore.dispatch();

				case WINDOW_SHOW:
					window.onShow.dispatch();

				case WINDOW_HIDE:
					window.onHide.dispatch();
			}
		}
	}

	private function updateTimer():Void
	{
		#if (lime_cffi && !macro)
		if (Timer.sRunningTimers.length > 0)
		{
			var currentTime = System.getTimer();
			var foundStopped = false;

			for (timer in Timer.sRunningTimers)
			{
				if (timer.mRunning)
				{
					if (currentTime >= timer.mFireAt)
					{
						timer.mFireAt += timer.mTime;
						timer.run();
					}
				}
				else
				{
					foundStopped = true;
				}
			}

			if (foundStopped)
			{
				Timer.sRunningTimers = Timer.sRunningTimers.filter(function(val)
				{
					return val.mRunning;
				});
			}
		}

		#if target.threaded
		#if haxe5
		haxe.EventLoop.getThreadLoop(sys.thread.Thread.current()).loopOnce();
		#else
		sys.thread.Thread.current().events.progress();
		#end
		#else
		@:privateAccess haxe.EntryPoint.processEvents();
		#end
		#end
	}
}

@:keep private class ApplicationEventInfo
{
	public var deltaTime:Float;
	public var type:ApplicationEventType;

	public function new(type:ApplicationEventType = null, deltaTime:Float = 0.0)
	{
		this.type = type;
		this.deltaTime = deltaTime;
	}

	public function clone():ApplicationEventInfo
	{
		return new ApplicationEventInfo(type, deltaTime);
	}
}

private enum abstract ApplicationEventType(Int)
{
	var THEME_CHANGE = 0;
	var UPDATE = 1;
	var EXIT = 2;
}

@:keep private class ClipboardEventInfo
{
	public var type:ClipboardEventType;

	public function new(type:ClipboardEventType = null)
	{
		this.type = type;
	}

	public function clone():ClipboardEventInfo
	{
		return new ClipboardEventInfo(type);
	}
}

private enum abstract ClipboardEventType(Int)
{
	var UPDATE = 0;
}

@:keep private class DropEventInfo
{
	public var data:String;
	public var source:String;
	public var windowID:Int;
	public var x:Float;
	public var y:Float;
	public var type:DropEventType;

	public function new(type:DropEventType = null, data = null, source = null, windowID:Int = 0, x:Float = 0, y:Float = 0)
	{
		this.type = type;
		this.data = data;
		this.source = source;
		this.windowID = 0;
		this.x = x;
		this.y = y;
	}

	public function clone():DropEventInfo
	{
		return new DropEventInfo(type, data, source, windowID, x, y);
	}
}

private enum abstract DropEventType(Int)
{
	var DROP_FILE = 0;
	var DROP_TEXT = 1;
	var DROP_BEGIN = 2;
	var DROP_COMPLETE = 3;
	var DROP_POSITION = 4;
}

@:keep private class GamepadEventInfo
{
	public var axis:Int;
	public var button:Int;
	public var id:Int;
	public var type:GamepadEventType;
	public var axisValue:Float;
	public var timestamp:Float;
	public var sensor:Int;
	public var sensorX:Float;
	public var sensorY:Float;
	public var sensorZ:Float;
	public var sensorTimestamp:Float;

	public function new(type:GamepadEventType = null, id:Int = 0, button:Int = 0, axis:Int = 0, value:Float = 0, timestamp:Float = 0, sensor:Int = 0,
			sensorX:Float = 0, sensorY:Float = 0, sensorZ:Float = 0, sensorTimestamp:Float = 0)
	{
		this.type = type;
		this.id = id;
		this.button = button;
		this.axis = axis;
		this.axisValue = value;
		this.timestamp = timestamp;
		this.sensor = sensor;
		this.sensorX = sensorX;
		this.sensorY = sensorY;
		this.sensorZ = sensorZ;
		this.sensorTimestamp = sensorTimestamp;
	}

	public function clone():GamepadEventInfo
	{
		return new GamepadEventInfo(type, id, button, axis, axisValue, timestamp, sensor, sensorX, sensorY, sensorZ, sensorTimestamp);
	}
}

private enum abstract GamepadEventType(Int)
{
	var AXIS_MOVE = 0;
	var BUTTON_DOWN = 1;
	var BUTTON_UP = 2;
	var CONNECT = 3;
	var DISCONNECT = 4;
	var SENSOR_UPDATE = 5;
}

@:keep private class JoystickEventInfo
{
	public var id:Int;
	public var index:Int;
	public var type:JoystickEventType;
	public var eventValue:Int;
	public var x:Float;
	public var y:Float;
	public var timestamp:Float;
	public var sensor:Int;
	public var sensorX:Float;
	public var sensorY:Float;
	public var sensorZ:Float;
	public var sensorTimestamp:Float;

	public function new(type:JoystickEventType = null, id:Int = 0, index:Int = 0, value:Int = 0, x:Float = 0, y:Float = 0, timestamp:Float = 0,
			sensor:Int = 0, sensorX:Float = 0, sensorY:Float = 0, sensorZ:Float = 0, sensorTimestamp:Float = 0)
	{
		this.type = type;
		this.id = id;
		this.index = index;
		this.eventValue = value;
		this.x = x;
		this.y = y;
		this.timestamp = timestamp;
		this.sensor = sensor;
		this.sensorX = sensorX;
		this.sensorY = sensorY;
		this.sensorZ = sensorZ;
		this.sensorTimestamp = sensorTimestamp;
	}

	public function clone():JoystickEventInfo
	{
		return new JoystickEventInfo(type, id, index, eventValue, x, y, timestamp, sensor, sensorX, sensorY, sensorZ, sensorTimestamp);
	}
}

private enum abstract JoystickEventType(Int)
{
	var AXIS_MOVE = 0;
	var HAT_MOVE = 1;
	var BUTTON_DOWN = 2;
	var BUTTON_UP = 3;
	var CONNECT = 4;
	var DISCONNECT = 5;
	var SENSOR_UPDATE = 6;
}

@:keep private class KeyEventInfo
{
	public var keyCode:Float;
	public var modifier:Int;
	public var type:KeyEventType;
	public var windowID:Int;
	public var timestamp:Float;

	public function new(type:KeyEventType = null, windowID:Int = 0, keyCode:Float = 0, modifier:Int = 0, timestamp:Float = 0)
	{
		this.type = type;
		this.windowID = windowID;
		this.keyCode = keyCode;
		this.modifier = modifier;
		this.timestamp = timestamp;
	}

	public function clone():KeyEventInfo
	{
		return new KeyEventInfo(type, windowID, keyCode, modifier, timestamp);
	}
}

private enum abstract KeyEventType(Int)
{
	var KEY_DOWN = 0;
	var KEY_UP = 1;
}

@:keep private class MouseEventInfo
{
	public var button:Int;
	public var movementX:Float;
	public var movementY:Float;
	public var type:MouseEventType;
	public var windowID:Int;
	public var x:Float;
	public var y:Float;
	public var clickCount:Int;

	public function new(type:MouseEventType = null, windowID:Int = 0, x:Float = 0, y:Float = 0, button:Int = 0, movementX:Float = 0, movementY:Float = 0,
			clickCount:Int = 0)
	{
		this.type = type;
		this.windowID = 0;
		this.x = x;
		this.y = y;
		this.button = button;
		this.movementX = movementX;
		this.movementY = movementY;
		this.clickCount = clickCount;
	}

	public function clone():MouseEventInfo
	{
		return new MouseEventInfo(type, windowID, x, y, button, movementX, movementY, clickCount);
	}
}

private enum abstract MouseEventType(Int)
{
	var MOUSE_DOWN = 0;
	var MOUSE_UP = 1;
	var MOUSE_MOVE = 2;
	var MOUSE_WHEEL = 3;
}

@:keep private class RenderEventInfo
{
	public var type:RenderEventType;

	public function new(type:RenderEventType = null)
	{
		this.type = type;
	}

	public function clone():RenderEventInfo
	{
		return new RenderEventInfo(type);
	}
}

private enum abstract RenderEventType(Int)
{
	var RENDER = 0;
	var RENDER_CONTEXT_LOST = 1;
	var RENDER_CONTEXT_RESTORED = 2;
}

@:keep private class SensorEventInfo
{
	public var id:Int;
	public var x:Float;
	public var y:Float;
	public var z:Float;
	public var type:SensorType;

	public function new(type:SensorType = null, id:Int = 0, x:Float = 0, y:Float = 0, z:Float = 0)
	{
		this.type = type;
		this.id = id;
		this.x = x;
		this.y = y;
		this.z = z;
	}

	public function clone():SensorEventInfo
	{
		return new SensorEventInfo(type, id, x, y, z);
	}
}

@:keep private class TextEventInfo
{
	public var id:Int;
	public var length:Int;
	public var start:Int;
	public var text:String;
	public var type:TextEventType;
	public var windowID:Int;

	public function new(type:TextEventType = null, windowID:Int = 0, text = null, start:Int = 0, length:Int = 0)
	{
		this.type = type;
		this.windowID = windowID;
		this.text = text;
		this.start = start;
		this.length = length;
	}

	public function clone():TextEventInfo
	{
		return new TextEventInfo(type, windowID, text, start, length);
	}
}

private enum abstract TextEventType(Int)
{
	var TEXT_INPUT = 0;
	var TEXT_EDIT = 1;
}

@:keep private class TouchEventInfo
{
	public var device:Int;
	public var dx:Float;
	public var dy:Float;
	public var id:Int;
	public var pressure:Float;
	public var type:TouchEventType;
	public var x:Float;
	public var y:Float;
	public var timestamp:Float;

	public function new(type:TouchEventType = null, x:Float = 0, y:Float = 0, id:Int = 0, dx:Float = 0, dy:Float = 0, pressure:Float = 0, device:Int = 0,
			timestamp:Float = 0)
	{
		this.type = type;
		this.x = x;
		this.y = y;
		this.id = id;
		this.dx = dx;
		this.dy = dy;
		this.pressure = pressure;
		this.device = device;
		this.timestamp = timestamp;
	}

	public function clone():TouchEventInfo
	{
		return new TouchEventInfo(type, x, y, id, dx, dy, pressure, device, timestamp);
	}
}

private enum abstract TouchEventType(Int)
{
	var TOUCH_START = 0;
	var TOUCH_END = 1;
	var TOUCH_MOVE = 2;
}

@:keep private class GestureEventInfo
{
	public var x:Float;
	public var y:Float;
	public var state:GestureEventType;
	public var magnification:Float;
	public var rotation:Float;
	public var panTranslationX:Float;
	public var panTranslationY:Float;
	public var panVelocityX:Float;
	public var panVelocityY:Float;
	public var scrollX:Float;
	public var scrollY:Float;
	public var momentumScrollX:Float;
	public var momentumScrollY:Float;

	public function new(x:Float = 0.0, y:Float = 0.0, state:GestureEventType = GESTURE_END, magnification:Float = 0.0, rotation:Float = 0.0,
			panTranslationX:Float = 0.0, panTranslationY:Float = 0.0, panVelocityX:Float = 0.0, panVelocityY:Float = 0.0, scrollX:Float = 0.0,
			scrollY:Float = 0.0, momentumScrollX:Float = 0.0, momentumScrollY:Float = 0.0)
	{
		this.x = 0.0;
		this.y = 0.0;
		this.state = GESTURE_END;
		this.magnification = 0.0;
		this.rotation = 0.0;
		this.panTranslationX = 0.0;
		this.panTranslationY = 0.0;
		this.panVelocityX = 0.0;
		this.panVelocityY = 0.0;
		this.scrollX = 0.0;
		this.scrollY = 0.0;
		this.momentumScrollX = 0.0;
		this.momentumScrollY = 0.0;
	}

	public function clone():GestureEventInfo
	{
		return new GestureEventInfo(x, y, state, magnification, rotation, panTranslationX, panTranslationY, panVelocityX, panVelocityY);
	}
}

private enum abstract GestureEventType(Int)
{
	var GESTURE_START = 0;
	var GESTURE_MOVE = 1;
	var GESTURE_END = 2;
	var GESTURE_CANCEL = 3;
}

@:keep private class WindowEventInfo
{
	public var height:Int;
	public var type:WindowEventType;
	public var width:Int;
	public var windowID:Int;
	public var x:Int;
	public var y:Int;

	public function new(type:WindowEventType = null, windowID:Int = 0, width:Int = 0, height:Int = 0, x:Int = 0, y:Int = 0)
	{
		this.type = type;
		this.windowID = windowID;
		this.width = width;
		this.height = height;
		this.x = x;
		this.y = y;
	}

	public function clone():WindowEventInfo
	{
		return new WindowEventInfo(type, windowID, width, height, x, y);
	}
}

private enum abstract WindowEventType(Int)
{
	var WINDOW_ACTIVATE = 0;
	var WINDOW_CLOSE = 1;
	var WINDOW_DEACTIVATE = 2;
	var WINDOW_ENTER = 3;
	var WINDOW_EXPOSE = 4;
	var WINDOW_FOCUS_IN = 5;
	var WINDOW_FOCUS_OUT = 6;
	var WINDOW_LEAVE = 7;
	var WINDOW_MAXIMIZE = 8;
	var WINDOW_MINIMIZE = 9;
	var WINDOW_MOVE = 10;
	var WINDOW_RESIZE = 11;
	var WINDOW_RESTORE = 12;
	var WINDOW_SHOW = 13;
	var WINDOW_HIDE = 14;
	var WINDOW_SCALE_CHANGED = 15;
}

@:keep private class OrientationEventInfo
{
	public var orientation:Int;
	public var display:Int;
	public var type:OrientationEventType;

	public function new(type:OrientationEventType = null, orientation:Int = 0, display:Int = -1)
	{
		this.type = type;
		this.orientation = orientation;
		this.display = display;
	}

	public function clone():OrientationEventInfo
	{
		return new OrientationEventInfo(type, orientation, display);
	}
}

private enum abstract OrientationEventType(Int)
{
	var DISPLAY_ORIENTATION_CHANGE = 0;
	var DEVICE_ORIENTATION_CHANGE = 1;
}

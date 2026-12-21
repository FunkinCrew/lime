package lime.ui;

import haxe.Int64;

import lime._internal.backend.native.NativeCFFI;
import lime.app.Event;
import lime.system.PowerInfo;
import lime.system.SensorType;

@:access(lime._internal.backend.native.NativeCFFI)
class Joystick
{
	public static var devices = new Map<Int, Joystick>();
	public static var onConnect = new Event<Joystick->Void>();

	public var connected(default, null):Bool;
	public var id(default, null):Int;
	public var guid(get, never):String;
	public var name(get, never):String;
	public var type(get, never):JoystickType;
	public var numAxes(get, never):Int;
	public var numButtons(get, never):Int;
	public var numHats(get, never):Int;
	public var onAxisMove = new Event<Int->Float->Void>();
	public var onHatMove = new Event<Int->JoystickHatPosition->Void>();
	public var onButtonDown = new Event<Int->Void>();
	public var onButtonUp = new Event<Int->Void>();
	public var onDisconnect = new Event<Void->Void>();
	public var onSensorUpdate = new Event<SensorType->Float->Float->Float->Int64->Void>();

	public function new(id:Int)
	{
		this.id = id;
		connected = true;
	}

	public function getPowerInfo():PowerInfo
	{
		#if (lime_cffi && !macro)
		var result:Dynamic = NativeCFFI.lime_joystick_get_power_info(this.id);

		if (result != null)
		{
			var powerInfo:PowerInfo = new PowerInfo();
			powerInfo.percent = result.percent;
			powerInfo.state = result.state;
			return powerInfo;
		}
		#end

		return null;
	}

	public function hasRumble():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_has_rumble(this.id);
		#elseif (js && html5)
		var devices = __getDeviceData();
		var hapticActuator = Joystick.__getHapticActuator(devices[this.id]);
		return hapticActuator?.effects?.has('dual-rumble') ?? false;
		#else
		return false;
		#end
	}

	public function rumble(lowFrequencyRumble:Float, highFrequencyRumble:Float, duration:Int):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_rumble(this.id, lowFrequencyRumble, highFrequencyRumble, duration);
		#elseif (js && html5)
		var devices = __getDeviceData();
		var hapticActuator = Joystick.__getHapticActuator(devices[this.id]);
		if (hapticActuator != null)
		{
			hapticActuator.playEffect('dual-rumble', {
				duration: duration,
				strongMagnitude: lowFrequencyRumble / 0xFFFF,
				weakMagnitude: highFrequencyRumble / 0xFFFF
			});
		}
		return hapticActuator != null;
		#else
		return false;
		#end
	}

	public function hasRumbleTriggers():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_has_rumble_triggers(this.id);
		#elseif (js && html5)
		var devices = __getDeviceData();
		var hapticActuator = Joystick.__getHapticActuator(devices[this.id]);
		return hapticActuator?.effects?.has('trigger-rumble') ?? false;
		#else
		return false;
		#end
	}

	public function rumbleTriggers(lowFrequencyRumble:Float, highFrequencyRumble:Float, duration:Int):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_rumble_triggers(this.id, lowFrequencyRumble, highFrequencyRumble, duration);
		#elseif (js && html5)
		var devices = __getDeviceData();
		var hapticActuator = Joystick.__getHapticActuator(devices[this.id]);
		if (hapticActuator != null)
		{
			hapticActuator.playEffect('trigger-rumble', {
				duration: duration,
				strongMagnitude: lowFrequencyRumble / 0xFFFF,
				weakMagnitude: highFrequencyRumble / 0xFFFF
			});
		}
		return hapticActuator != null;
		#else
		return false;
		#end
	}

	public function hasRGBLED():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_has_rgb_led(this.id);
		#else
		return false;
		#end
	}

	public function hasMonoLED():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_has_mono_led(this.id);
		#else
		return false;
		#end
	}

	public function setLED(red:Int, green:Int, blue:Int):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_set_led(this.id, red, green, blue);
		#else
		return false;
		#end
	}

	public function hasSensor(type:SensorType):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_has_sensor(this.id, type);
		#else
		return false;
		#end
	}

	public function setSensorEnabled(type:SensorType, enabled:Bool):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_set_sensor_enabled(this.id, type, enabled);
		#else
		return false;
		#end
	}

	public function isSensorEnabled(type:SensorType):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_is_sensor_enabled(this.id, type);
		#else
		return false;
		#end
	}

	public function getSensorDataRate(type:SensorType):Float
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_get_sensor_data_rate(this.id, type);
		#else
		return 0;
		#end
	}

	public function getSensorData(type:SensorType):Array<Float>
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_get_sensor_data(this.id, type);
		#else
		return null;
		#end
	}

	@:noCompletion private static function __connect(id:Int):Void
	{
		if (!devices.exists(id))
		{
			var joystick = new Joystick(id);
			devices.set(id, joystick);
			onConnect.dispatch(joystick);
		}
	}

	@:noCompletion private static function __disconnect(id:Int):Void
	{
		var joystick = devices.get(id);
		if (joystick != null)
			joystick.connected = false;
		devices.remove(id);
		if (joystick != null)
			joystick.onDisconnect.dispatch();
	}

	#if (js && html5)
	@:noCompletion private static function __getDeviceData():Array<js.html.Gamepad>
	{
		var res:Array<js.html.Gamepad> = null;

		try
		{
			res = (untyped navigator.getGamepads) ? untyped navigator.getGamepads() : (untyped navigator.webkitGetGamepads) ? untyped navigator.webkitGetGamepads() : null;
		}
		catch (err:Dynamic)
		{
			// if something went wrong, treat it the same as when navigator.getGamepads doesn't exist
			// we probably don't have permission to use this feature
		}

		return res;
	}

	@:noCompletion private static function __getHapticActuator(gamepad:js.html.Gamepad):Null<Dynamic>
	{
		var hapticActuators = untyped gamepad.hapticActuators;
		var vibrationActuator = untyped gamepad.vibrationActuator;

		if (hapticActuators != null)
		{
			return hapticActuators[0];
		}

		return vibrationActuator;
	}
	#end

	// Get & Set Methods
	@:noCompletion private inline function get_guid():String
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_get_device_guid(this.id);
		#elseif (js && html5)
		var devices = __getDeviceData();
		return devices[this.id].id;
		#else
		return null;
		#end
	}

	@:noCompletion private inline function get_name():String
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_get_device_name(this.id);
		#elseif (js && html5)
		var devices = __getDeviceData();
		return devices[this.id].id;
		#else
		return null;
		#end
	}

	@:noCompletion private inline function get_type():JoystickType
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_get_device_type(this.id);
		#else
		return UNKNOWN;
		#end
	}

	@:noCompletion private inline function get_numAxes():Int
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_get_num_axes(this.id);
		#elseif (js && html5)
		var devices = __getDeviceData();
		return devices[this.id].axes.length;
		#else
		return 0;
		#end
	}

	@:noCompletion private inline function get_numButtons():Int
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_get_num_buttons(this.id);
		#elseif (js && html5)
		var devices = __getDeviceData();
		return devices[this.id].buttons.length;
		#else
		return 0;
		#end
	}

	@:noCompletion private inline function get_numHats():Int
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_joystick_get_num_hats(this.id);
		#else
		return 0;
		#end
	}
}

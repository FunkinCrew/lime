package lime.ui;

import haxe.Int64;

import lime._internal.backend.native.NativeCFFI;
import lime.app.Event;
import lime.system.PowerInfo;
import lime.system.SensorType;

@:access(lime._internal.backend.native.NativeCFFI)
@:access(lime.ui.Joystick)
class Gamepad
{
	public static var devices = new Map<Int, Gamepad>();
	public static var onConnect = new Event<Gamepad->Void>();

	public var connected(default, null):Bool;
	public var id(default, null):Int;
	public var guid(get, never):String;
	public var name(get, never):String;
	public var type(get, never):GamepadType;
	public var onAxisMove = new Event<GamepadAxis->Float->Void>();
	public var onButtonDown = new Event<GamepadButton->Void>();
	public var onButtonUp = new Event<GamepadButton->Void>();
	public var onAxisMovePrecise = new Event<GamepadAxis->Float->haxe.Int64->Void>();
	public var onButtonDownPrecise = new Event<GamepadButton->haxe.Int64->Void>();
	public var onButtonUpPrecise = new Event<GamepadButton->haxe.Int64->Void>();
	public var onDisconnect = new Event<Void->Void>();
	public var onSensorUpdate = new Event<SensorType->Float->Float->Float->Int64->Void>();

	#if (js && html5)
	private var __jsGamepad:js.html.Gamepad;
	#end

	public function new(id:Int)
	{
		this.id = id;
		connected = true;

		#if (js && html5)
		var devices = Joystick.__getDeviceData();
		__jsGamepad = devices[this.id];
		#end
	}

	public static function addMappings(mappings:Array<String>):Void
	{
		#if (lime_cffi && !macro)
		NativeCFFI.lime_gamepad_add_mappings(mappings);
		#end
	}

	public function getButtonLabel(button:GamepadButton):GamepadButtonLabel
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_get_button_label(this.id, button);
		#else
		return UNKNOWN;
		#end
	}

	public function getPowerInfo():PowerInfo
	{
		#if (lime_cffi && !macro)
		var result:Dynamic = NativeCFFI.lime_gamepad_get_power_info(this.id);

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
		return NativeCFFI.lime_gamepad_has_rumble(this.id);
		#elseif (js && html5)
		var hapticActuator = Joystick.__getHapticActuator(this.__jsGamepad);
		return hapticActuator?.effects?.has('dual-rumble') ?? false;
		#else
		return false;
		#end
	}

	public function rumble(lowFrequencyRumble:Float, highFrequencyRumble:Float, duration:Int):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_rumble(this.id, lowFrequencyRumble, highFrequencyRumble, duration);
		#elseif (js && html5)
		var hapticActuator = Joystick.__getHapticActuator(this.__jsGamepad);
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
		return NativeCFFI.lime_gamepad_has_rumble_triggers(this.id);
		#elseif (js && html5)
		var hapticActuator = Joystick.__getHapticActuator(this.__jsGamepad);
		return hapticActuator?.effects?.has('trigger-rumble') ?? false;
		#else
		return false;
		#end
	}

	public function rumbleTriggers(lowFrequencyRumble:Float, highFrequencyRumble:Float, duration:Int):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_rumble_triggers(this.id, lowFrequencyRumble, highFrequencyRumble, duration);
		#elseif (js && html5)
		var hapticActuator = Joystick.__getHapticActuator(this.__jsGamepad);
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
		return NativeCFFI.lime_gamepad_has_rgb_led(this.id);
		#else
		return false;
		#end
	}

	public function hasMonoLED():Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_has_mono_led(this.id);
		#else
		return false;
		#end
	}

	public function setLED(red:Int, green:Int, blue:Int):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_set_led(this.id, red, green, blue);
		#else
		return false;
		#end
	}

	public function hasSensor(type:SensorType):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_has_sensor(this.id, type);
		#else
		return false;
		#end
	}

	public function setSensorEnabled(type:SensorType, enabled:Bool):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_set_sensor_enabled(this.id, type, enabled);
		#else
		return false;
		#end
	}

	public function isSensorEnabled(type:SensorType):Bool
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_is_sensor_enabled(this.id, type);
		#else
		return false;
		#end
	}

	public function getSensorDataRate(type:SensorType):Float
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_get_sensor_data_rate(this.id, type);
		#else
		return 0;
		#end
	}

	public function getSensorData(type:SensorType):Array<Float>
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_get_sensor_data(this.id, type);
		#else
		return null;
		#end
	}

	@:noCompletion private static function __connect(id:Int):Void
	{
		if (!devices.exists(id))
		{
			var gamepad = new Gamepad(id);
			devices.set(id, gamepad);
			onConnect.dispatch(gamepad);
		}
	}

	@:noCompletion private static function __disconnect(id:Int):Void
	{
		var gamepad = devices.get(id);
		if (gamepad != null)
			gamepad.connected = false;
		devices.remove(id);
		if (gamepad != null)
			gamepad.onDisconnect.dispatch();
	}

	// Get & Set Methods
	@:noCompletion private inline function get_guid():String
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_get_device_guid(this.id);
		#elseif (js && html5)
		return __jsGamepad.id;
		#else
		return null;
		#end
	}

	@:noCompletion private inline function get_name():String
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_get_device_name(this.id);
		#elseif (js && html5)
		return __jsGamepad.id;
		#else
		return null;
		#end
	}

	@:noCompletion private inline function get_type():GamepadType
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_gamepad_get_device_type(this.id);
		#else
		return UNKNOWN;
		#end
	}
}

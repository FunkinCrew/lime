package lime.system;

import lime._internal.backend.native.NativeCFFI;
import lime.app.Event;

@:access(lime._internal.backend.native.NativeCFFI)
class Sensor
{
	private static var devices:Map<Int, Sensor> = new Map<Int, Sensor>();

	public var id(default, null):Int;
	public var name(get, never):String;
	public var type(get, never):SensorType;
	public var onUpdate:Event<Float->Float->Float->Void> = new Event<Float->Float->Float->Void>();

	public function new(id:Int):Void
	{
		this.id = id;
	}

	public static function getSensors(type:SensorType = null):Array<Sensor>
	{
		#if (lime_cffi && !macro)
		final ids:Array<Int> = NativeCFFI.lime_sensor_get_devices();

		if (ids != null && ids.length > 0)
		{
			final sensors:Array<Sensor> = [];

			for (id in ids)
			{
				final sensor = devices.exists(id) ? devices.get(id) : new Sensor(id);

				if (type == null || sensor.type == type)
				{
					sensors.push(sensor);
				}
			}

			return sensors;
		}
		#end

		return [];
	}

	public function open():Bool
	{
		#if (lime_cffi && !macro)
		if (devices.exists(this.id))
		{
			return devices.get(this.id) == this;
		}
		else
		{
			final opened:Bool = NativeCFFI.lime_sensor_open(this.id);

			if (opened)
			{
				devices.set(this.id, this);
			}

			return opened;
		}
		#end

		return false;
	}

	public function close():Bool
	{
		#if (lime_cffi && !macro)
		if (devices.get(this.id) != this)
		{
			return false;
		}
		else
		{
			final closed:Bool = NativeCFFI.lime_sensor_close(this.id);

			if (closed)
			{
				devices.remove(this.id);
			}

			return closed;
		}
		#end

		return false;
	}

	@:noCompletion private inline function get_name():String
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_sensor_get_device_name(this.id);
		#else
		return null;
		#end
	}

	@:noCompletion private inline function get_type():SensorType
	{
		#if (lime_cffi && !macro)
		return NativeCFFI.lime_sensor_get_device_type(this.id);
		#else
		return UNKNOWN;
		#end
	}
}

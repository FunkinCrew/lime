package lime.system;

class PowerInfo
{
	public var percent(default, null):Int;
	public var state(default, null):PowerState;

	@:noCompletion
	private function new():Void {}

	public static function fromDynamic(object:Dynamic):PowerInfo
	{
		if (object != null)
		{
			var result:PowerInfo = new PowerInfo();
			result.percent = object.percent;
			result.state = object.state;
			return result;
		}

		return null;
	}
}

package lime.system.hidapi;

class HIDDeviceInfo
{
	public var path:String;
	public var vendorId:Int;
	public var productId:Int;
	public var serialNumber:String;
	public var releaseNumber:Int;
	public var manufacturer:String;
	public var product:String;
	public var usagePage:Int;
	public var usage:Int;
	public var interfaceNumber:Int;
	public var interfaceClass:Int;
	public var interfaceSubclass:Int;
	public var interfaceProtocol:Int;
	public var busType:HIDBusType;

	@:noCompletion
	private function new():Void {}

	public static function fromDynamic(object:Dynamic):HIDDeviceInfo
	{
		if (object != null)
		{
			final result:HIDDeviceInfo = new HIDDeviceInfo();
			result.path = object.path;
			result.vendorId = object.vendorId;
			result.productId = object.productId;
			result.serialNumber = object.serialNumber;
			result.releaseNumber = object.releaseNumber;
			result.manufacturer = object.manufacturer;
			result.product = object.product;
			result.usagePage = object.usagePage;
			result.usage = object.usage;
			result.interfaceNumber = object.interfaceNumber;
			result.interfaceClass = object.interfaceClass;
			result.interfaceSubclass = object.interfaceSubclass;
			result.interfaceProtocol = object.interfaceProtocol;
			result.busType = object.busType;
			return result;
		}

		return null;
	}
}

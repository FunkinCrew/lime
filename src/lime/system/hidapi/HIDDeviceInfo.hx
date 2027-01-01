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

	public function new():Void {}
}

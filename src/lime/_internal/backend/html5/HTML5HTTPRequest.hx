package lime._internal.backend.html5;

import haxe.io.Bytes;

import js.html.XMLHttpRequest;
import js.html.XMLHttpRequestResponseType;

import lime.app.Future;
import lime.app.Promise;
import lime.net.HTTPRequest;
import lime.net.HTTPRequestHeader;
import lime.utils.AssetType;

class HTML5HTTPRequest
{
	private static var activeRequests = 0;
	private static var requestLimit = 17;
	private static var requestQueue = new List<QueueItem>();

	private var binary:Bool;
	private var parent:_IHTTPRequest;
	private var request:XMLHttpRequest;

	public function new() {}

	public function cancel():Void
	{
		if (request != null)
		{
			request.abort();
		}
	}

	public function init(parent:_IHTTPRequest):Void
	{
		this.parent = parent;
	}

	private function load(uri:String, progress:Dynamic, readyStateChange:Dynamic):Void
	{
		request = new XMLHttpRequest();

		if (parent.method == POST)
		{
			if (request.upload != null)
				request.upload.addEventListener("progress", progress, false);
		}
		else
		{
			request.addEventListener("progress", progress, false);
		}

		request.onreadystatechange = readyStateChange;

		var query = "";

		if (parent.data == null)
		{
			for (key in parent.formData.keys())
			{
				if (query.length > 0)
					query += "&";
				var value:Dynamic = parent.formData.get(key);
				if (key.indexOf("[]") > -1 && (value is Array))
				{
					var arrayValue:String = Lambda.map(value, function(v:String)
					{
						return StringTools.urlEncode(v);
					}).join('&amp;${key}=');
					query += StringTools.urlEncode(key) + "=" + arrayValue;
				}
				else
				{
					query += StringTools.urlEncode(key) + "=" + StringTools.urlEncode(Std.string(value));
				}
			}

			if (parent.method == GET && query != "")
			{
				if (uri.indexOf("?") > -1)
				{
					uri += "&" + query;
				}
				else
				{
					uri += "?" + query;
				}

				query = "";
			}
		}

		request.open(Std.string(parent.method), uri, true);

		if (parent.timeout > 0)
		{
			request.timeout = parent.timeout;
		}

		if (binary)
		{
			request.responseType = ARRAYBUFFER;
		}

		var contentType = null;

		for (header in parent.headers)
		{
			if (header.name == "Content-Type")
			{
				contentType = header.value;
			}
			else
			{
				request.setRequestHeader(header.name, header.value);
			}
		}

		if (parent.contentType != null)
		{
			contentType = parent.contentType;
		}

		if (contentType == null)
		{
			if (parent.data != null)
			{
				contentType = "application/octet-stream";
			}
			else if (query != "")
			{
				contentType = "application/x-www-form-urlencoded";
			}
		}

		if (contentType != null)
		{
			request.setRequestHeader("Content-Type", contentType);
		}

		if (parent.withCredentials)
		{
			request.withCredentials = true;
		}

		if (parent.data != null)
		{
			request.send(parent.data.getData());
		}
		else
		{
			request.send(query);
		}
	}

	public function loadData(uri:String):Future<Bytes>
	{
		var promise = new Promise<Bytes>();

		if (activeRequests < requestLimit)
		{
			activeRequests++;
			__loadData(uri, promise);
		}
		else
		{
			requestQueue.add({
				instance: this,
				uri: uri,
				promise: promise,
				type: AssetType.BINARY,
			});
		}

		return promise.future;
	}

	public function loadText(uri:String):Future<String>
	{
		var promise = new Promise<String>();

		if (activeRequests < requestLimit)
		{
			activeRequests++;
			__loadText(uri, promise);
		}
		else
		{
			requestQueue.add({
				instance: this,
				uri: uri,
				promise: promise,
				type: AssetType.TEXT,
			});
		}

		return promise.future;
	}

	private static function processQueue():Void
	{
		if (activeRequests < requestLimit && requestQueue.length > 0)
		{
			activeRequests++;

			var queueItem = requestQueue.pop();

			switch (queueItem.type)
			{
				case TEXT:
					queueItem.instance.__loadText(queueItem.uri, queueItem.promise);

				case BINARY:
					queueItem.instance.__loadData(queueItem.uri, queueItem.promise);

				default:
					activeRequests--;
			}
		}
	}

	private function processResponse():Void
	{
		if (parent.enableResponseHeaders)
		{
			parent.responseHeaders = [];
			var name:String;
			var value:String;

			for (line in request.getAllResponseHeaders().split("\n"))
			{
				name = StringTools.trim(line.substr(0, line.indexOf(":")));
				value = StringTools.trim(line.substr(line.indexOf(":") + 1));

				if (name != "")
				{
					parent.responseHeaders.push(new HTTPRequestHeader(name, value));
				}
			}
		}

		parent.responseStatus = request.status;
	}

	public function __loadData(uri:String, promise:Promise<Bytes>):Void
	{
		var progress = function(event)
		{
			promise.progress(event.loaded, event.total);
		}

		var readyStateChange = function(event)
		{
			if (request.readyState != 4)
				return;

			var bytes = null;
			if (request.responseType == NONE)
			{
				if (request.responseText != null)
				{
					bytes = Bytes.ofString(request.responseText);
				}
			}
			else if (request.response != null)
			{
				bytes = Bytes.ofData(request.response);
			}

			if (request.status != null && ((request.status >= 200 && request.status < 400)))
			{
				processResponse();
				promise.complete(bytes);
			}
			else
			{
				processResponse();
				promise.error(new _HTTPRequestErrorResponse(request.status, bytes));
			}

			request = null;

			activeRequests--;
			processQueue();
		}

		binary = true;
		load(uri, progress, readyStateChange);
	}

	private function __loadText(uri:String, promise:Promise<String>):Void
	{
		var progress = function(event)
		{
			promise.progress(event.loaded, event.total);
		}

		var readyStateChange = function(event)
		{
			if (request.readyState != 4)
				return;

			if (request.status != null && ((request.status >= 200 && request.status < 400)))
			{
				processResponse();
				promise.complete(request.responseText);
			}
			else
			{
				processResponse();
				promise.error(new _HTTPRequestErrorResponse(request.status, request.responseText));
			}

			request = null;

			activeRequests--;
			processQueue();
		}

		binary = false;
		load(uri, progress, readyStateChange);
	}


}

@:dox(hide) typedef QueueItem =
{
	var instance:HTML5HTTPRequest;
	var type:AssetType;
	var promise:Dynamic;
	var uri:String;
}

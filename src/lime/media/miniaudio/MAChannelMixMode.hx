package lime.media.miniaudio;

#if (!lime_doc_gen || lime_miniaudio)
enum abstract MAChannelMixMode(Int) from Int to Int from UInt to UInt
{
	var MA_CHANNEL_MIX_MODE_RECTANGULAR = 0;
	var MA_CHANNEL_MIX_MODE_SIMPLE = 1;
}
#end

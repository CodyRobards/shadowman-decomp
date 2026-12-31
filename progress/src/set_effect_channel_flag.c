extern char gEffectState[];

/**
 * Sets one effect channel's flag byte: writes value (callers pass -1 to arm
 * or 0 to clear, right after init_effect_channel) at gEffectState[channel +
 * 0x4A]. get_effect_channel_flag reads the same byte; get_effect_index
 * reads the neighbouring active byte at +0x48.
 */
void set_effect_channel_flag(int channel, char value) { char *channelBase = gEffectState + channel; channelBase[0x4A] = value; }

/** Returns the active/index byte of an effect channel at gEffectState[channel + 0x48]. */
unsigned char get_effect_index(int channel) { unsigned char *channelBase = (unsigned char*)gEffectState + channel; return channelBase[0x48]; }

/** Returns the flag byte of an effect channel at gEffectState[channel + 0x4A], written by set_effect_channel_flag. */
char get_effect_channel_flag(int channel) { char *channelBase = gEffectState + channel; return channelBase[0x4A]; }

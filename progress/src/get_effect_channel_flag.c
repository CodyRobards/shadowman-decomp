extern char gEffectState[];
/**
 * Returns the flag byte for an effect channel: gEffectState[channel + 0x4A] (written by
 * set_effect_channel_flag). update_effect_channel compares it against -1 to decide whether the
 * channel's effect is still active/continuing.
 */
signed char get_effect_channel_flag(int channel) { signed char *state = (signed char*)gEffectState + channel; return state[0x4A]; }


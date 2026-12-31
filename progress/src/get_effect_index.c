extern char gEffectState[];
void set_effect_channel_flag(int channel, char flag) { char *state = gEffectState + channel; state[0x4A] = flag; }
/**
 * Returns this effect channel's effect index (byte at offset 0x48 of its
 * gEffectState record). Callers use it to index the effect table for the
 * channel's update/setup/charge logic; 0 means no effect is loaded.
 */
unsigned char get_effect_index(int channel) { unsigned char *state = (unsigned char *)gEffectState + channel; return state[0x48]; }
char get_effect_channel_flag(int channel) { char *state = gEffectState + channel; return state[0x4A]; }

extern char gEffectState[];
signed char get_effect_channel_flag(int a) { signed char *p = (signed char*)gEffectState + a; return p[0x4A]; }


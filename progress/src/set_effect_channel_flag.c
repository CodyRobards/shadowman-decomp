extern char gEffectState[];
void set_effect_channel_flag(int a, char b) { char *p = gEffectState + a; p[0x4A] = b; }
unsigned char get_effect_index(int a) { unsigned char *p = (unsigned char*)gEffectState + a; return p[0x48]; }
char get_effect_channel_flag(int a) { char *p = gEffectState + a; return p[0x4A]; }

extern char gEffectState[];
void func_8026B718(int a, char b) { char *p = gEffectState + a; p[0x4A] = b; }
unsigned char get_effect_index(int a) { unsigned char *p = (unsigned char*)gEffectState + a; return p[0x48]; }
char func_8026B744(int a) { char *p = gEffectState + a; return p[0x4A]; }

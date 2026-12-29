typedef struct { s16 a; s8 b; s8 c; s8 d; s8 e; } E;
s8 func_8023646C(s32);
s16 func_8023648C(s32);
extern u32 gLightColorCount;
extern E gLightColorTable[];

void func_802621D0(s32 arg0, u32 arg1) {
    gLightColorCount = 0;
    if (arg1 != 0) {
        do {
            gLightColorTable[gLightColorCount].a = func_8023648C(arg0);
            gLightColorTable[gLightColorCount].b = func_8023646C(arg0);
            gLightColorTable[gLightColorCount].c = func_8023646C(arg0);
            gLightColorTable[gLightColorCount].d = func_8023646C(arg0);
            gLightColorCount++;
        } while (gLightColorCount < arg1);
    }
}


typedef struct { s16 a; s8 b; s8 c; s8 d; s8 e; } E;
s8 stream_read_u8(s32);
s16 stream_read_s16(s32);
extern u32 gLightColorCount;
extern E gLightColorTable[];

void func_802621D0(s32 arg0, u32 arg1) {
    gLightColorCount = 0;
    if (arg1 != 0) {
        do {
            gLightColorTable[gLightColorCount].a = stream_read_s16(arg0);
            gLightColorTable[gLightColorCount].b = stream_read_u8(arg0);
            gLightColorTable[gLightColorCount].c = stream_read_u8(arg0);
            gLightColorTable[gLightColorCount].d = stream_read_u8(arg0);
            gLightColorCount++;
        } while (gLightColorCount < arg1);
    }
}


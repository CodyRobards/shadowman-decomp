extern s32 D_80074BB0;
extern s32 func_80268AF8(s32);
f32 func_802C24F0(s32 arg0) {
    switch (arg0) {
    case 2: {
        s32 i = D_80074BB0;
        s8 *entry = (s8 *)0x209890 + i * 0x1C;
        if (*(s16 *)(entry + 8) == 0) {
            return *(f32 *)0x2177F4;
        }
        {
            s32 v = func_80268AF8(4);
            s32 q = v / 100;
            f32 *obj = *(f32 **)0x217834;
            return (obj[9] * (f32)q + *(f32 *)0x218374) * obj[8];
        }
    }
    case 3: return ((f32 *)*(void **)0x217814)[9] * ((f32 *)*(void **)0x217814)[8];
    case 9: return ((f32 *)*(void **)0x217914)[9] * ((f32 *)*(void **)0x217914)[8];
    case 14: return ((f32 *)*(void **)0x217854)[9] * ((f32 *)*(void **)0x217854)[8];
    case 30: return ((f32 *)*(void **)0x2178D4)[9] * ((f32 *)*(void **)0x2178D4)[8];
    case 32: return ((f32 *)*(void **)0x217954)[9] * ((f32 *)*(void **)0x217954)[8];
    case 33: return ((f32 *)*(void **)0x217994)[9] * ((f32 *)*(void **)0x217994)[8];
    case 34: return ((f32 *)*(void **)0x2179D4)[9] * ((f32 *)*(void **)0x2179D4)[8];
    case 35: return ((f32 *)*(void **)0x2179B4)[9] * ((f32 *)*(void **)0x2179B4)[8];
    default: return 0.0f;
    }
}

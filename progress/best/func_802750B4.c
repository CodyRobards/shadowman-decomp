s32 func_8026FCC4(s32, f32, s32, s32, f32, s32, f32);
s32 func_802753F0(void);
s32 func_802776D8(s32);
extern s32 D_212078;
extern void *D_8006A4FC;
extern f32 D_80075568[];
extern s32 D_8007AFC0;
extern s32 D_8007AFD0;
extern void *D_8007AFF8;
extern f32 D_8007B0A4;
#define p D_80075568
typedef struct { f32 v; } Field_f32;
typedef struct { s32 v; } Field_s32;
typedef struct { s8 v; } Field_s8;
typedef struct { u8 v; } Field_u8;
s32 func_802750B4(s32 arg0, f32 arg1) {
char *__repair_addr;

    s32 *__base_D_212078;
    f32 t0, t1;
    if ((((Field_u8 *) ((u8 *)D_8007AFF8 + 0x3C))->v) == 4) {
        if (arg1 > 0.0f) {
            (((Field_s8 *) ((u8 *)D_8007AFF8 + 0x4F))->v) = 0;
            (((Field_f32 *) ((u8 *)D_8007AFF8 + 0x70))->v) = p[9];
            (((Field_f32 *) ((u8 *)D_8007AFF8 + 0x74))->v) = p[10];
            (((Field_f32 *) ((u8 *)D_8007AFF8 + 0x78))->v) = p[11];
            (((Field_s32 *) ((u8 *)D_8007AFF8 + 0x44))->v) |= 0x40;
            func_802776D8(arg0 & 0xFF);
            func_802753F0();
            return 1;
        }
        t0 = (((Field_f32 *) ((u8 *)D_8007AFF8 + 0x6C))->v);
        t1 = *(f32 *)0x214250;
        D_8007B0A4 = t0;
        if (t0 != t1) {
            (((Field_f32 *) ((u8 *)D_8007AFF8 + 0x6C))->v) = t1;
            (((Field_s32 *) ((u8 *)D_8007AFF8 + 0x44))->v) &= ~0x400;
        }
        (((Field_f32 *) ((u8 *)&D_8007AFD0 + 0))->v) = p[9];
        (((Field_f32 *) ((u8 *)&D_8007AFD0 + 8))->v) = p[11];
        (((Field_f32 *) ((u8 *)&D_8007AFD0 + 4))->v) = (*(f32 *)0x214254) + (p[10]);
        (((Field_f32 *) ((u8 *)&D_8007AFC0 + 0))->v) = (((Field_f32 *) ((u8 *)D_8006A4FC + 0x24))->v);
        __base_D_212078 = &D_212078;
__repair_addr = (char *)((u8 *)__base_D_212078 - 0x30 + (((Field_u8 *) ((u8 *)D_8007AFF8 + 0x40))->v) * 108 + 0x30);

        (((Field_f32 *) ((u8 *)&D_8007AFC0 + 4))->v) = (((Field_f32 *) ((u8 *)D_8006A4FC + 0x28))->v)
            + *(f32 *)(__repair_addr)
            + *(f32 *)0x214258;
        (((Field_f32 *) ((u8 *)&D_8007AFC0 + 8))->v) = (((Field_f32 *) ((u8 *)D_8006A4FC + 0x2C))->v);
        func_8026FCC4(D_8007AFC0, (((Field_f32 *) ((u8 *)&D_8007AFC0 + 4))->v), (((Field_s32 *) ((u8 *)&D_8007AFC0 + 8))->v),
                      D_8007AFD0, (((Field_f32 *) ((u8 *)&D_8007AFD0 + 4))->v), (((Field_s32 *) ((u8 *)&D_8007AFD0 + 8))->v),
                      *(f32 *)0x21425C);
    }
    return 0;
}

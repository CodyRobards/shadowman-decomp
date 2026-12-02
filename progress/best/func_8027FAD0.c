s32 func_80113AD0();
s32 func_8023A0DC(s32, s32, f32, void *, void *);
s32 func_8023B714();
s32 func_8027003C();
s32 func_8027006C();
s32 func_8027206C();
extern char D_800321A8[];
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern s32 D_8007B110;
extern f32 D_80214980;

typedef struct { f32 v; } Field_f32;
typedef struct { s16 v; } Field_s16;
typedef struct { s32 v; } Field_s32;
void func_8027FAD0(void) {
    void *__repair_gptr1;
    s32 sp18[14], sp48;
    s32 temp_v0;
    s32 temp_v1;

    D_8007B110 = 0x4B0;
    func_8027003C();
    __repair_gptr1 = D_8006A4FC;
    ((char **)D_8007AFF8)[0x114 / 4] = D_800321A8;
    (((Field_s32 *) ((char *)D_8007AFF8 + 0x44))->v) |= 4;
    (((Field_f32 *) ((char *)D_8007AFF8 + 0xB0))->v) = *(f32 *)((char *)__repair_gptr1 + 0x24);
    (((Field_f32 *) ((char *)D_8007AFF8 + 0xB4))->v) = *(f32 *)((char *)__repair_gptr1 + 0x28);
    (((Field_f32 *) ((char *)D_8007AFF8 + 0xB8))->v) = *(f32 *)((char *)__repair_gptr1 + 0x2C);
    (((Field_s16 *) ((char *)D_8007AFF8 + 0x9C))->v) = 0x12C;
    (((Field_f32 *) ((char *)D_8007AFF8 + 0xBC))->v) = *(f32 *)((char *)__repair_gptr1 + 0x24);
    (((Field_f32 *) ((char *)D_8007AFF8 + 0xC0))->v) = *(f32 *)((char *)__repair_gptr1 + 0x28) + D_80214980;
    (((Field_f32 *) ((char *)D_8007AFF8 + 0xC4))->v) = *(f32 *)((char *)__repair_gptr1 + 0x2C);
    (((Field_s16 *) ((char *)D_8007AFF8 + 0x9E))->v) = 0x320;
    (((Field_s32 *) ((char *)D_8007AFF8 + 0x48))->v) &= ~0x40;
    (((Field_s32 *) ((char *)__repair_gptr1 + 0x18))->v) = 0;
    temp_v0 = func_80113AD0();
    (((Field_s32 *) ((char *)D_8006A4FC + 0x20))->v) = 0;
    temp_v1 = temp_v0 / 360;
    (((Field_f32 *) ((char *)D_8006A4FC + 0x1C))->v) = (f32)(temp_v0 - temp_v1 * 360);
    func_8023B714((char *)D_8006A4FC + 0x18, &sp18, (char *)D_8006A4FC + 0x24, temp_v1 * 3);
    func_8023A0DC(0, 0, (f32)(func_80113AD0() % *(s16 *)((char *)D_8007AFF8 + 0x9C)), &sp48, &sp18);
    (((Field_s16 *) ((char *)D_8007AFF8 + 0xA2))->v) = (s16)((func_80113AD0() & 0x3F) + 0x3F);
    (((Field_f32 *) ((char *)D_8006A4FC + 0x1C))->v) = (f32)(func_80113AD0() % 360);
    (((Field_s16 *) ((char *)D_8007AFF8 + 0x90))->v) = 0;
    func_8027206C(0, 0);
    (((Field_s32 *) ((char *)D_8007AFF8 + 0x44))->v) = (*(s32 *)((char *)D_8007AFF8 + 0x44) & ~2) | 0x100000;
    func_8027006C();
}

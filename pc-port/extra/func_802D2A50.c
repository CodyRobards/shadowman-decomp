/* PC port of the in-build asm callback at 0x802D2A50 (low alias 0x002D2A50),
 * labelled func_802D2A48+8 in the decompilation. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

extern u8 D_8007DB9B;
extern s32 D_8005E9CC;
extern u16 D_80075534;
extern s32 D_800458F0;
extern u8 D_8007C328;
extern u8 D_80075568[];

s32 func_80231D44(f32, f32, f32, void *);
void func_802D2B40(s32);
static f32 pc_lowf(unsigned int a) { return *(f32 *)(unsigned long)a; }

void func_802D2A50(void *arg0) {
    u8 *p;
    if (D_8007DB9B != 0) return;
    if (D_8005E9CC != -1) return;
    if (D_80075534 & 4) return;
    p = (u8 *)(unsigned long)*(u32 *)((u8 *)arg0 + 8);
    if (D_800458F0 != 0) {
        s32 v = *(s32 *)(p + 4);
        f32 y = *(f32 *)(D_80075568 + 0x28) - pc_lowf(0x219B48U);
        f32 x = *(f32 *)(D_80075568 + 0x24);
        s32 z = *(s32 *)(D_80075568 + 0x2C);
        if (v != 1) return;
        if (func_80231D44(x, y, z, p + 8)) {
            D_8007C328 = (u8)v;
        }
    } else {
        s32 v;
        f32 y, x;
        s32 z;
        if (*(s32 *)(p + 4) != 0) return;
        y = *(f32 *)(D_80075568 + 0x28) - pc_lowf(0x219B44U);
        x = *(f32 *)(D_80075568 + 0x24);
        z = *(s32 *)(D_80075568 + 0x2C);
        if (func_80231D44(x, y, z, p + 8)) {
            func_802D2B40(*(s32 *)(p + 0));
        }
    }
}

extern f32 D_8007558C;
extern f32 D_80075590;
extern f32 D_80075594;
extern f32 D_80075568[];
extern u8 D_2177EC[];
void func_8025D960(f32 *a, f32 b);
void func_8023FA1C(void *a, void *b, void *c);
void func_8023F818(void *a, f32 b);
void func_8023F58C(void *a, void *b, void *c);

void func_802A7D38(u8 *arg0, f32 arg1) {
    f32 sp10[4];
    union { s32 w[3]; f32 f[3]; } blk;
    f32 out[4];
    s32 a3, t0, t1;

    if (arg0[0x50] & 2) {
        sp10[0] = D_80075568[9] - *(f32 *)(arg0 + 0x54);
        sp10[1] = D_80075568[10] - *(f32 *)(arg0 + 0x58);
        sp10[2] = D_80075568[11] - *(f32 *)(arg0 + 0x5C);
        a3 = *(s32 *)(arg0 + 0x6C);
        t0 = *(s32 *)(arg0 + 0x70);
        t1 = *(s32 *)(arg0 + 0x74);
        blk.w[0] = a3;
        blk.w[1] = t0;
        blk.w[2] = t1;
        func_8025D960(blk.f, arg1);
        func_8023FA1C(blk.f, sp10, out);
        func_8023F818(out, arg1);
        func_8023F58C(out, blk.f, arg0 + 0x6C);
        *(f32 *)(arg0 + 0x6C) = *(f32 *)(arg0 + 0x6C) * *(f32 *)0x216314 * *(f32 *)(*(u8 **)(D_2177EC + (*(s16 *)(arg0 + 0x52) << 5) + 8) + 0x1C);
        *(f32 *)(arg0 + 0x70) = *(f32 *)(arg0 + 0x70) * *(f32 *)0x216314 * *(f32 *)(*(u8 **)(D_2177EC + (*(s16 *)(arg0 + 0x52) << 5) + 8) + 0x1C);
        *(f32 *)(arg0 + 0x74) = *(f32 *)(arg0 + 0x74) * *(f32 *)0x216314 * *(f32 *)(*(u8 **)(D_2177EC + (*(s16 *)(arg0 + 0x52) << 5) + 8) + 0x1C);
    }
}

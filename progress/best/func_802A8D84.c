s32 func_8021E990(f32, f32, s32 *, u8, s32, s32, s32);
s32 func_80296738(s32);
extern s32 D_8002C1B0;
extern s32 D_800619F0;

void func_802A8D84(void *arg0) {
    f32 temp_fv0;
    f32 temp_fv0f;
    s32 temp_v0;
    s32 var_v1;
    s32 *p;
    s32 *temp;
    f32 temp2;
    u8 pad[16];

    if (0) { pad[0] = 0; }
    temp = (s32 *)((s8 *)arg0 + 0x40);
    temp_v0 = func_80296738(*temp);
    p = &D_8002C1B0;
    *p = temp_v0;
    if (temp_v0 != 0) {
        temp2 = *(f32 *)((s8 *)arg0 + 0x34);
        temp_fv0 = temp2;
        temp_fv0f = *(f32 *)0x2163C4;
        do { if (!(temp_fv0f <= temp_fv0)) {
            var_v1 = (s32) temp_fv0;
        } else {
            var_v1 = (s32) (temp_fv0 - temp_fv0f); var_v1 = var_v1 | 0x80000000;
        } } while (0);
        func_8021E990(*(f32 *)((s8 *)arg0 + 0x54), *(f32 *)((s8 *)arg0 + 0x58), p, *(u8 *)((s8 *)&D_800619F0 + 2), *(s32 *)((s8 *)arg0 + 0x5C), *(s32 *)((s8 *)arg0 + 0x20), *p + (var_v1 * 0x10));
    }
}

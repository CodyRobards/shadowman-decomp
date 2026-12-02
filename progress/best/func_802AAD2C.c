typedef struct { u8 pad_0[0x10]; void *f10; u8 pad_14[0x24]; f32 f38; u8 pad_3C[0xC]; u8 f48; u8 f49; u8 f4A; u8 pad_4B[0x3]; s16 f4E; u8 f50; u8 pad_51[0x3]; u32 f54; u32 f58; u32 f5C; } PtrRec_temp_v0;
extern u32 D_8007BD44;
void *func_802A5EC4(s32 a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5);
void *func_802AAD2C(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    PtrRec_temp_v0 *p;
    u32 t0, t1, t2;
    if (D_8007BD44 >= 5U) return NULL;
    p = func_802A5EC4(arg0, arg1, arg3, arg4, 0, 0);
    if (p != NULL) {
        p->f4E = 0;
        p->f10 = arg2;
        if (arg2 != NULL) {
            t0 = *(u32 *)((u8 *)arg2 + 0x24);
            t1 = *(u32 *)((u8 *)arg2 + 0x28);
            t2 = *(u32 *)((u8 *)arg2 + 0x2C);
            *(u32 *)((u8 *)p + 0x60) = t0;
            *(u32 *)((u8 *)p + 0x64) = t1;
            *(u32 *)((u8 *)p + 0x68) = t2;
        } else {
            *(u32 *)((u8 *)p + 0x60) = p->f54;
            *(u32 *)((u8 *)p + 0x64) = p->f58;
            *(u32 *)((u8 *)p + 0x68) = p->f5C;
            *(f32 *)((u8 *)p + 0x60) += *(f32 *)arg1 * (*(f32 *)0x2164E0);
            *(f32 *)((u8 *)p + 0x64) += *(f32 *)((u8 *)arg1 + 4) * (*(f32 *)0x2164E0);
            *(f32 *)((u8 *)p + 0x68) += *(f32 *)((u8 *)arg1 + 8) * (*(f32 *)0x2164E0);
        }
        p->f48 = 0xFF; p->f49 = 0xFF; p->f4A = 0xFF;
        p->f50 |= 1;
        p->f38 = *(f32 *)0x2164E4;
        D_8007BD44 += 1;
    }
    return p;
}

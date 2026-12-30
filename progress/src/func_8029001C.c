extern s32 traceLineOfSight(f32 *, f32 *, f32, s32);
extern void *gBody;
extern u8 gTraceResultByte;
extern s32 gCamera;

u8 func_8029001C(void) {
    register s32 *__base_D_80075568;
    f32 sp10[3];
    f32 sp20[3];

    __base_D_80075568 = &gCamera;
    sp10[0] = (*(f32 *)((char *)(__base_D_80075568) + 0x24));
    sp10[1] = (*(f32 *)((char *)(__base_D_80075568) + 0x28)) + *(f32 *)0x215640;
    sp10[2] = (*(f32 *)((char *)(__base_D_80075568) + 0x2C));
    sp20[0] = (*(f32 *)((char *)(gBody) + 0x24));
    sp20[1] = (*(f32 *)((char *)(gBody) + 0x28));
    sp20[2] = (*(f32 *)((char *)(gBody) + 0x2C));
    traceLineOfSight(sp20, sp10, 20.0f, 1);
    return gTraceResultByte;
}

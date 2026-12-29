/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 update_aim_entry(s32, s32, s32, s32 *, s32, s32, f32); /* extern */
extern s32 gBody;
extern s32 gCameraPos;
extern void *gActor;
extern f32 D_8007B268;
extern f32 D_8007B264;
extern f32 D_8007B26C;

void func_802916D8(void) {
    void **__base_D_8007AFF8;
    s32 *__base_D_8006A4FC;
    __base_D_8007AFF8 = &gActor;
    __base_D_8006A4FC = &gBody;
    update_aim_entry(7, 0, (*(s32 *)((char *)((*__base_D_8007AFF8)) + 0x10C)), &gCameraPos, (*(&gBody)) + 0x18, (*__base_D_8006A4FC) + 0x24, D_8007B26C);
    update_aim_entry(8, 0, (*(s32 *)((char *)((*__base_D_8007AFF8)) + 0x10C)), &gCameraPos, (*__base_D_8006A4FC) + 0x18, (*__base_D_8006A4FC) + 0x24, D_8007B264);
    update_aim_entry(9, 0, (*(s32 *)((char *)((*__base_D_8007AFF8)) + 0x10C)), &gCameraPos, (*__base_D_8006A4FC) + 0x18, (*__base_D_8006A4FC) + 0x24, D_8007B268);
}


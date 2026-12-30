/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

f32 absolute_yaw_difference(f32, f32);                        /* extern */
f32 get_actor_yaw_difference(s32 *, void *);               /* extern */
s32 commit_actor_attack(u8);                          /* extern */
extern u8 gWeaponInfo[];
extern void *gBody;
extern void *gActor;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x20, 0x24], gap at: 0x18. */
void func_8027BF80(void) {
    u8 *__base_D_212078;
    void **__base_D_8007AFF8;
    f32 temp_fs0;
    f32 temp_fs0f;

    __base_D_8007AFF8 = &gActor;
    commit_actor_attack((*(u8 *)((char *)((*__base_D_8007AFF8)) + 0x3B)));
    __base_D_212078 = gWeaponInfo;
    temp_fs0 = (f32) (*(u16 *)((char *)((*__base_D_8007AFF8)) + 0x2C));
    temp_fs0f = (f32) (*(s8 *)((char *)((((*(u8 *)((char *)((*__base_D_8007AFF8)) + 0x40)) * 0x6C) + __base_D_212078)) + 0xD));
    if (temp_fs0f < absolute_yaw_difference(get_actor_yaw_difference(__base_D_212078, (*__base_D_8007AFF8)), temp_fs0)) {
        (*(f32 *)((char *)(gBody) + 0x1C)) = (f32) (*(u16 *)((char *)((*__base_D_8007AFF8)) + 0x2C));
    }
}


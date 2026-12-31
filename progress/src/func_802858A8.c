extern void *gBody;
extern f32 gCameraPosY;
extern void *gActor;
extern u8 gWeaponInfo[];
s32 apply_weapon_camera_shake(f32);

void func_802858A8(void) {
    u8 *base;
    u8 *p;
    f64 d;
    d = (f64)(*(f32 *)((u8 *)gBody + 0x28) - gCameraPosY);
    if (fabs(d) < *(f64 *)0x00214EB8) {
        base = gWeaponInfo;
        p = base + *(u8 *)((u8 *)gActor + 0x40) * 0x6C;
        apply_weapon_camera_shake(*(f32 *)(p + 0x10));
    }
}


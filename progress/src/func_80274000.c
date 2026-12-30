extern void *gActor;
extern char gWeaponInfo[];
f32 func_80272214();
f32 get_actor_yaw_difference();
s32 commit_actor_attack();

s32 func_80274000(f32 arg0, f32 arg1, s32 arg2) {
    f32 temp_fs0;
    f32 temp_fv0;
    u8 *p;
    u8 *temp;

    if (*(s16 *)((char *)gActor + 0x20) == -1) {
        if (*(u8 *)((char *)gActor + 0x3C) == 4) {
            temp_fs0 = *(f32 *)0x214144;
            if ((func_80272214(gActor) == temp_fs0) && (((f32 (*)(f32))func_80272214)(arg1) != temp_fs0)) {
                temp_fv0 = get_actor_yaw_difference();
                if ((*(f32 *)0x214148 < temp_fv0) && (temp_fv0 < *(f32 *)0x21414C)) {
                    *(s32 *)((char *)gActor + 0x44) |= 0x40;
                    commit_actor_attack(arg2 & 0xFF);
                    temp = (u8 *)gWeaponInfo;
                    p = temp + *(u8 *)((char *)gActor + 0x40) * 0x6C;
                    *(u8 *)((char *)gActor + 0x54) = p[0x44];
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}

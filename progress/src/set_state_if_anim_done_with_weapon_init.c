/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 set_state_if_anim_done();
extern char gWeaponInfo[];
extern void *gActor;

typedef struct { unsigned char pad[68]; int value; } __repair_field_44;
s32 set_state_if_anim_done_with_weapon_init(s32 arg0) {
    char *__base_D_212078;
    if (!((((__repair_field_44 *)gActor)->value) & 0x2000)) {
        __base_D_212078 = gWeaponInfo;
        (*(u16 *)((char *)(gActor) + 0x5A)) = (u16) (*(u16 *)((char *)((((*(u8 *)((char *)(gActor) + 0x40)) * 0x6C) + __base_D_212078)) + 6));
    }
    (((__repair_field_44 *)gActor)->value) |= 0x2000;
    (*(s8 *)((char *)(gActor) + 0x54)) = 0xA;
    return set_state_if_anim_done(arg0 & 0xFF) & 0xFF;
}

